#pragma once

#include <list>
#include <vector>

#include "../abilities/AbilityContext.h"
#include "../core/Position.h"
#include "Robot.h"

class GameField;

class RobotManager : public AbilityContext {
public:
    explicit RobotManager(GameField& field);
    void SetLogger(Logger* logger) { logger_ = logger; }
    void LogRobot(const Robot& robot, LogLevel level, std::string_view message) const;
    void LogAbility(const Robot& robot, LogLevel level, std::string_view name, std::optional<Position> target,
                    std::string_view reason = {}) const override;
    bool IsInside(const Position& position) const;

    void CreateRobots(const std::vector<Position>& player_spawns,
                      const std::vector<Position>& enemy_spawns,
                      const std::vector<int>& enemy_ranks = {});
    void TransferControlledFrom(RobotManager& previous, const Position& position);

    void RestoreRobots(std::vector<RobotState> states, std::size_t controlled_index);
    void RemoveDeadRobots();
    void SwitchControlIfNeeded();
    void RestoreEnergyForAll(int amount);

    bool HasAlivePlayer() const;
    bool HasAliveEnemy() const;

    Robot* GetControlled() const { return controlled_robot_; }
    const std::list<Robot>& GetAll() const { return robots_; }
    std::list<Robot>& GetAll() { return robots_; }

    Robot* GetRobotAt(int x, int y) override;
    bool IsPassable(int x, int y) const override;
    void TeleportRobot(Robot& robot, int x, int y) override;
    const std::list<Robot>& GetAllRobots() const override;

    bool MoveRobot(Robot &robot, Direction direction);

private:
    static constexpr int kDefaultHealth = 100;
    static constexpr int kDefaultEnergy = 50;
    static constexpr int kDefaultAttack = 20;
    static constexpr int kDefaultRequiredExp = 30;

    GameField& field_;
    Logger* logger_ = nullptr;
    std::list<Robot> robots_;
    Robot* controlled_robot_ = nullptr;

    Position NextPosition(const Position &from, Direction direction) const;
};