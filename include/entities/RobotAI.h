#pragma once

#include <random>
#include "Direction.h"
#include "Position.h"

class Robot;
class RobotManager;
class GameField;
class AbilityContext;

class RobotAI {
public:
    RobotAI();
    explicit RobotAI(const std::mt19937& state) : generator_(state) {}
    const std::mt19937& GetRandomState() const { return generator_; }

    void TakeTurn(Robot& robot, RobotManager& manager, GameField& field);

private:
    Robot* FindNearestOpponent(const Robot& from, const RobotManager& manager) const;
    void MoveTowards(Robot& robot, const Position& target,  GameField& field, RobotManager& manager);

    bool TryUseRandomAbility(Robot& robot, AbilityContext& context);

    Direction PrimaryDirection(int dx, int dy) const;
    Direction RandomOtherDirection(Direction primary);

    std::mt19937 generator_;
    static constexpr int kDirectionsCount = 4;
};