#include "../../include/entities/RobotManager.h"

#include "../../include/core/GameField.h"
#include "HealAbility.h"
#include "TeleportAbility.h"
#include "Position.h"
#include <memory>
#include <random>
#include <stdexcept>
#include <utility>

#include "logging/Logger.h"

RobotManager::RobotManager(GameField& field) : field_(field) {}

void RobotManager::LogRobot(const Robot& robot, LogLevel level, std::string_view message) const {
    robot.LogAction(logger_, &robot == controlled_robot_, level, message);
}

void RobotManager::LogAbility(const Robot& robot, LogLevel level, std::string_view name,
                              std::optional<Position> target, std::string_view reason) const {
    if (!logger_ || !logger_->IsEnabled(level)) return;
    std::string message = (level == LogLevel::GameError ? "cannot use " : "used ") + std::string(name);
    if (target) message += " targeting " + target->ToString();
    if (!reason.empty()) message += ": " + std::string(reason);
    LogRobot(robot, level, message);
}

bool RobotManager::IsInside(const Position& position) const {
    return field_.IsInside(position);
}

void RobotManager::CreateRobots(const std::vector<Position>& player_spawns,
                                const std::vector<Position>& enemy_spawns,
                                const std::vector<int>& enemy_ranks) {
    for (const auto& pos : player_spawns) {
        robots_.emplace_back(kDefaultHealth, kDefaultEnergy, kDefaultAttack,
                             kDefaultRequiredExp, false, pos);
        field_.PlaceRobot(robots_.back());
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 1);

    for (std::size_t i = 0; i < enemy_spawns.size(); ++i) {
        robots_.emplace_back(kDefaultHealth, kDefaultEnergy, kDefaultAttack,
                             kDefaultRequiredExp, true, enemy_spawns[i]);
        Robot& enemy = robots_.back();
        if (!enemy_ranks.empty()) {
            enemy.InitializeRank(enemy_ranks.at(i));
        }
        field_.PlaceRobot(enemy);

        if (dis(gen) == 0) {
            enemy.AddAbility(std::make_shared<HealAbility>());
        } else {
            enemy.AddAbility(std::make_shared<TeleportAbility>());
        }
    }

    SwitchControlIfNeeded();
}

void RobotManager::RestoreRobots(std::vector<RobotState> states, std::size_t controlled_index) {
    if (!robots_.empty() || controlled_index >= states.size()
        || states[controlled_index].is_enemy || states[controlled_index].health <= 0) {
        throw std::runtime_error("invalid controlled robot");
    }

    for (std::size_t index = 0; index < states.size(); ++index) {
        auto& state = states[index];
        if (!field_.IsPassable(state.position) || field_.GetRobotAt(state.position)) {
            throw std::runtime_error("invalid or duplicate robot position");
        }
        Robot expected(kDefaultHealth, kDefaultEnergy, kDefaultAttack, kDefaultRequiredExp,
                       state.is_enemy, state.position);
        expected.InitializeRank(state.rank);
        const auto initial = expected.GetState();
        if (state.max_health != initial.max_health || state.max_energy != initial.max_energy
            || state.attack != initial.attack || state.required_experience != initial.required_experience) {
            throw std::runtime_error("robot characteristics do not match its rank");
        }
        robots_.emplace_back(std::move(state));
        Robot& robot = robots_.back();
        field_.PlaceRobot(robot);
        if (index == controlled_index) controlled_robot_ = &robot;
    }
}

void RobotManager::TransferControlledFrom(RobotManager& previous, const Position& position) {
    for (auto it = previous.robots_.begin(); it != previous.robots_.end(); ++it) {
        if (&*it == previous.controlled_robot_) {
            previous.field_.RemoveRobot(it->GetPosition());
            previous.controlled_robot_ = nullptr;
            robots_.splice(robots_.begin(), previous.robots_, it);
            controlled_robot_ = &*it;
            controlled_robot_->PrepareForNextLevel(position);
            field_.PlaceRobot(*controlled_robot_);
            return;
        }
    }
    throw std::runtime_error("previous level has no controlled robot");
}

void RobotManager::RemoveDeadRobots() {
    SwitchControlIfNeeded();
    auto it = robots_.begin();
    while (it != robots_.end()) {
        if (!it->IsAlive()) {
            field_.RemoveRobot(it->GetPosition());
            it = robots_.erase(it);
        } else {
            ++it;
        }
    }
}

Robot* RobotManager::GetRobotAt(int x, int y) {
    return field_.GetRobotAt(Position(x, y));
}

bool RobotManager::IsPassable(int x, int y) const {
    return field_.IsPassable(Position(x, y));
}

void RobotManager::TeleportRobot(Robot& robot, int x, int y) {
    const auto before = robot.GetPosition();
    const Position target(x, y);
    field_.MoveRobotOnField(robot, before, target);
    LogRobot(robot, LogLevel::GameInfo, "teleported from " + before.ToString() + " to " + target.ToString());
}

const std::list<Robot>& RobotManager::GetAllRobots() const {
    return robots_;
}

void RobotManager::SwitchControlIfNeeded() {
    if (controlled_robot_ != nullptr && controlled_robot_->IsAlive()) {
        return;
    }

    controlled_robot_ = nullptr;

    for (auto& robot : robots_) {
        if (robot.IsEnemy()) continue;
        if (!robot.IsAlive()) continue;

        controlled_robot_ = &robot;
        return;
    }
}

void RobotManager::RestoreEnergyForAll(int amount) {
    for (auto& robot : robots_) {
        robot.IncreaseEnergy(amount);
    }
}

bool RobotManager::HasAlivePlayer() const {
    for (const auto& robot : robots_) {
        if (!robot.IsEnemy() && robot.IsAlive()) return true;
    }
    return false;
}

bool RobotManager::HasAliveEnemy() const {
    for (const auto& robot : robots_) {
        if (robot.IsEnemy() && robot.IsAlive()) return true;
    }
    return false;
}

bool RobotManager::MoveRobot(Robot& robot, Direction direction) {
    if (!robot.CanMove()) {
        LogRobot(robot, LogLevel::GameError, "movement blocked by slowing");
        return false;
    }
    const Position before = robot.GetPosition();
    int remaining = robot.GetSpeed();
    Position current_pos = before;

    while (remaining > 0) {
        const Position next = NextPosition(current_pos, direction);

        if (!field_.IsPassable(next)) {
            const char* reason = IsInside(next) ? "impassable cell " : "outside the field ";
            LogRobot(robot, LogLevel::GameError, std::string("movement blocked: ") + reason + next.ToString());
            break;
        }

        Robot* other = field_.GetRobotAt(next);
        if (other != nullptr) {
            robot.InteractWith(*other, logger_, &robot == controlled_robot_);
            break;
        }

        const int cost = field_.GetDifficulty(next);
        if (cost > remaining) {
            LogRobot(robot, LogLevel::GameError, "not enough movement points for " + next.ToString());
            break;
        }

        field_.MoveRobotOnField(robot, current_pos, next);
        current_pos = next;
        remaining -= cost;

        const auto& cell_statuses = field_.GetCellStatuses(next);

        if (!cell_statuses.empty()) {
            for (const auto& status : cell_statuses) {
                status.Apply(robot);
            }
            field_.RemoveRandomStatusFromCell(next);
        }
    }

    const auto after = robot.GetPosition();
    const bool moved = after.GetX() != before.GetX() || after.GetY() != before.GetY();
    if (moved) LogRobot(robot, LogLevel::GameInfo, "moved from " + before.ToString() + " to " + after.ToString());
    return moved;
}

Position RobotManager::NextPosition(const Position& from, Direction direction) const {
    const int x = from.GetX();
    const int y = from.GetY();

    switch (direction) {
        case Direction::kUp:    return Position(x, y - 1);
        case Direction::kDown:  return Position(x, y + 1);
        case Direction::kLeft:  return Position(x - 1, y);
        case Direction::kRight: return Position(x + 1, y);
    }
    return from;
}