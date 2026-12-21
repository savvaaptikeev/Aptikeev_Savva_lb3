#include "../../include/entities/RobotAI.h"
#include "abilities/AbilityRequest.h"

#include <climits>
#include <cstdlib>

#include "../../include/core/Direction.h"
#include "../../include/core/GameField.h"
#include "../../include/entities/Robot.h"
#include "../../include/entities/RobotManager.h"

namespace {
    Position NextFrom(const Position& from, Direction direction) {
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

    Direction Opposite(Direction direction) {
        switch (direction) {
            case Direction::kUp:    return Direction::kDown;
            case Direction::kDown:  return Direction::kUp;
            case Direction::kLeft:  return Direction::kRight;
            case Direction::kRight: return Direction::kLeft;
        }
        return direction;
    }
}

RobotAI::RobotAI() : generator_(std::random_device{}()) {}

void RobotAI::TakeTurn(Robot& robot, RobotManager& manager, GameField& field) {
    manager.LogRobot(robot, LogLevel::GameInfo, "takes an AI turn");
    if (TryUseRandomAbility(robot, manager)) {
        return;
    }

    Robot* target = FindNearestOpponent(robot, manager);
    if (target != nullptr) {
        MoveTowards(robot, target->GetPosition(), field, manager);
    }
}

bool RobotAI::TryUseRandomAbility(Robot& robot, AbilityContext& context) {
    if (robot.GetAbilities().empty()) return false;

    std::uniform_int_distribution<> chance(1, 100);
    if (chance(generator_) > 30) return false;

    auto ability = robot.GetAbilities().front();
    std::string name = ability->GetName();

    if (name == "Heal (Self)") {
        if (robot.GetHealth() < robot.GetMaxHealth()) {
            return ability->Use(AbilityRequest(robot, context));
        }
    }
    else if (name == "Teleport") {
        std::uniform_int_distribution<> dist(-5, 5);
        int tx = robot.GetPosition().GetX() + dist(generator_);
        int ty = robot.GetPosition().GetY() + dist(generator_);

        return ability->Use(AbilityRequest(robot, context, Position(tx, ty)));
    }

    return false;
}

Robot* RobotAI::FindNearestOpponent(const Robot& from,
                                    const RobotManager& manager) const {
    Robot* nearest = nullptr;
    int min_distance = INT_MAX;

    const Position from_pos = from.GetPosition();

    for (const auto& candidate : manager.GetAll()) {
        if (&candidate == &from) continue;
        if (candidate.IsEnemy() == from.IsEnemy()) continue;
        if (!candidate.IsAlive()) continue;

        const Position pos = candidate.GetPosition();
        const int distance = std::abs(from_pos.GetX() - pos.GetX())
                             + std::abs(from_pos.GetY() - pos.GetY());

        if (distance < min_distance) {
            min_distance = distance;
            nearest = const_cast<Robot*>(&candidate);
        }
    }

    return nearest;
}

Direction RobotAI::PrimaryDirection(int dx, int dy) const {
    const int abs_dx = std::abs(dx);
    const int abs_dy = std::abs(dy);

    if (abs_dx >= abs_dy) {
        if (dx > 0) {
            return Direction::kRight;
        }
        return Direction::kLeft;
    }
    if (dy > 0) {
        return Direction::kDown;
    }
    return Direction::kUp;
}

Direction RobotAI::RandomOtherDirection(Direction primary) {
    Direction candidates[kDirectionsCount - 1];
    int count = 0;

    const Direction all[kDirectionsCount] = {
            Direction::kUp, Direction::kDown,
            Direction::kLeft, Direction::kRight
    };

    for (int i = 0; i < kDirectionsCount; ++i) {
        if (all[i] != primary) {
            candidates[count++] = all[i];
        }
    }

    std::uniform_int_distribution<> dis(0, count - 1);
    return candidates[dis(generator_)];
}

void RobotAI::MoveTowards(Robot& robot, const Position& target,  GameField& field, RobotManager& manager) {
    const Position robot_pos = robot.GetPosition();
    const int dx = target.GetX() - robot_pos.GetX();
    const int dy = target.GetY() - robot_pos.GetY();

    if (dx == 0 && dy == 0) return;

    const Direction primary = PrimaryDirection(dx, dy);

    const Position next = NextFrom(robot_pos, primary);
    Robot* other = field.GetRobotAt(next);

    if (other != nullptr) {
        manager.MoveRobot(robot, primary);
        return;
    }

    if (manager.MoveRobot(robot, primary)) {
        return;
    }

    const Direction random_dir = RandomOtherDirection(primary);
    manager.MoveRobot(robot, random_dir);
}
