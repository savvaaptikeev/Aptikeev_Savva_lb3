#include "core/GameSession.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "abilities/AreaDamageAbility.h"
#include "abilities/HealAbility.h"
#include "abilities/RangedStrikeAbility.h"
#include "abilities/TeleportAbility.h"
#include "commands/RangedStrikeCommand.h"

GameSession::GameSession(LevelData level, GameSession* previous)
    : board_(std::move(level.field)), robot_manager_(board_) {
    if (level.player_spawns.empty()) {
        throw std::runtime_error("level has no player start");
    }
    const Position player_start = level.player_spawns.front();
    if (previous) {
        level.player_spawns.erase(level.player_spawns.begin());
    }
    robot_manager_.CreateRobots(level.player_spawns, level.enemy_spawns, level.enemy_ranks);
    if (previous) {
        robot_manager_.TransferControlledFrom(previous->robot_manager_, player_start);
        CheckLevelResult();
    } else {
        AddLearningChoices(*robot_manager_.GetControlled());
        phase_ = SessionPhase::InitialAbility;
    }
}

GameSession::GameSession(GameField field, std::vector<RobotState> robots, std::size_t controlled_index,
                         SessionPhase phase, const std::mt19937& ai_state)
    : board_(std::move(field)), robot_manager_(board_), ai_(ai_state), phase_(phase) {
    robot_manager_.RestoreRobots(std::move(robots), controlled_index);
    const Robot& player = *robot_manager_.GetControlled();
    if (std::none_of(GetRobots().begin(), GetRobots().end(), [](const Robot& robot) {
            return robot.IsEnemy();
        })) {
        throw std::runtime_error("level has no enemy robots");
    }

    if (phase_ == SessionPhase::Upgrade) {
        if (player.GetPendingLevelUps() == 0) {
            throw std::runtime_error("upgrade phase has no pending rank increase");
        }
        BuildUpgradeChoices(player);
        if (choices_.empty()) throw std::runtime_error("upgrade phase has no choices");
        return;
    }
    if ((phase_ != SessionPhase::Command && phase_ != SessionPhase::InitialAbility)
        || !robot_manager_.HasAliveEnemy()
        || std::any_of(GetRobots().begin(), GetRobots().end(), [](const Robot& robot) {
            return !robot.IsAlive();
        })) {
        throw std::runtime_error("invalid state for an active turn");
    }

    if (phase_ == SessionPhase::InitialAbility) {
        if (controlled_index != 0 || std::any_of(GetRobots().begin(), GetRobots().end(),
                [](const Robot& robot) {
                    const auto state = robot.GetState();
                    return state.health != state.max_health || state.energy != state.max_energy
                        || state.experience != 0 || state.pending_level_ups != 0
                        || !robot.GetStatusNames().empty()
                        || (!state.is_enemy && (state.rank != 1 || !state.abilities.empty()));
                })) {
            throw std::runtime_error("initial ability phase requires a fresh level");
        }
        AddLearningChoices(player);
    }
}

std::vector<const Robot*> GameSession::GetRangedTargets() const {
    return RangedStrikeCommand::GetTargets(robot_manager_);
}

CommandResult GameSession::CheckAbility(CommandType type) const {
    return Command::CheckAbility(robot_manager_.GetControlled(), type);
}

CommandResult GameSession::Execute(Command& command) {
    if (phase_ != SessionPhase::Command) return CommandResult::ActionFailed;

    const auto result = command.Execute(robot_manager_);
    if (result == CommandResult::ReturnToMenu) {
        result_ = LevelResult::ReturnToMenu;
        phase_ = SessionPhase::Finished;
    } else {
        if (const auto* robot = robot_manager_.GetControlled()) {
            robot_manager_.LogRobot(*robot, LogLevel::GameInfo, "completed player action");
        }
        PrepareUpgradeOrFinishTurn();
    }
    return result;
}

bool GameSession::SelectAbility(std::size_t index) {
    if ((phase_ != SessionPhase::InitialAbility && phase_ != SessionPhase::Upgrade)
        || index >= choices_.size()) {
        return false;
    }

    Robot& player = *robot_manager_.GetControlled();
    const auto& choice = choices_[index];
    if (choice.upgrade) {
        choice.ability->Upgrade();
        robot_manager_.LogRobot(player, LogLevel::GameInfo, "upgraded " + choice.ability->GetName()
            + " to level " + std::to_string(choice.ability->GetUpgradeLevel()));
    } else {
        player.AddAbility(choice.ability);
        robot_manager_.LogRobot(player, LogLevel::GameInfo, "learned " + choice.ability->GetName());
    }

    if (phase_ == SessionPhase::InitialAbility) {
        choices_.clear();
        CheckLevelResult();
    } else {
        player.DecreasePendingLevelUps();
        PrepareUpgradeOrFinishTurn();
    }
    return true;
}

void GameSession::AddLearningChoices(const Robot& player) {
    const std::shared_ptr<Ability> learnable[] = {
        std::make_shared<AreaDamageAbility>(),
        std::make_shared<RangedStrikeAbility>(),
        std::make_shared<HealAbility>(),
        std::make_shared<TeleportAbility>()
    };
    const auto& known = player.GetAbilities();
    for (const auto& ability : learnable) {
        const auto name = ability->GetName();
        if (std::none_of(known.begin(), known.end(), [&name](const auto& existing) {
                return existing->GetName() == name;
            })) {
            choices_.push_back({ability, false});
        }
    }
}

void GameSession::BuildUpgradeChoices(const Robot& player) {
    for (const auto& ability : player.GetAbilities()) {
        if (ability->CanBeUpgraded()) choices_.push_back({ability, true});
    }
    if (player.GetAbilities().size() < 4) AddLearningChoices(player);
}

void GameSession::PrepareUpgradeOrFinishTurn() {
    choices_.clear();
    Robot* player = robot_manager_.GetControlled();
    if (player && player->GetPendingLevelUps() > 0) {
        BuildUpgradeChoices(*player);
        if (!choices_.empty()) {
            phase_ = SessionPhase::Upgrade;
            return;
        }
        while (player->GetPendingLevelUps() > 0) player->DecreasePendingLevelUps();
    }
    FinishTurn();
}

void GameSession::FinishTurn() {
    TakeAlliesTurn();
    TakeEnemiesTurn();
    for (auto& robot : robot_manager_.GetAll()) {
        if (robot.IsAlive()) robot.ProcessStatusesTurnEnd();
    }
    robot_manager_.RemoveDeadRobots();
    robot_manager_.RestoreEnergyForAll(kEnergyRestorePerTurn);
    CheckLevelResult();
}

void GameSession::CheckLevelResult() {
    if (!robot_manager_.HasAlivePlayer()) {
        result_ = LevelResult::Defeat;
    } else if (!robot_manager_.HasAliveEnemy()) {
        result_ = LevelResult::Victory;
    }
    phase_ = result_ ? SessionPhase::Finished : SessionPhase::Command;
}

void GameSession::TakeAlliesTurn() {
    const Robot* controlled = robot_manager_.GetControlled();
    for (auto& ally : robot_manager_.GetAll()) {
        if (ally.IsEnemy() || !ally.IsAlive() || &ally == controlled) continue;
        ai_.TakeTurn(ally, robot_manager_, board_);
    }
}

void GameSession::TakeEnemiesTurn() {
    for (auto& enemy : robot_manager_.GetAll()) {
        if (!enemy.IsEnemy() || !enemy.IsAlive()) continue;
        ai_.TakeTurn(enemy, robot_manager_, board_);
    }
}
