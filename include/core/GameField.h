#pragma once

#include <vector>

#include "Cell.h"
#include "Position.h"
#include "Direction.h"

class Robot;

class GameField {
public:
    GameField(int size);

    bool IsInside(const Position &position) const;

    bool IsPassable(const Position &position) const;

    int GetSize() const { return size_; }

    void SetPassable(const Position &position, bool value);

    void MoveRobotOnField(Robot &robot, const Position &from, const Position &to);

    void PlaceRobot(Robot &robot);

    std::vector<Position> GetPlayerSpawnPositions() const;

    std::vector<Position> GetEnemySpawnPositions() const;

    void RemoveRobot(const Position &position);

    static constexpr int kMinSize = 10;
    static constexpr int kMaxSize = 25;
    static constexpr int kMaxCellStatuses = 2;

    void SetDifficulty(const Position &position, int value);

    int GetDifficulty(const Position &position) const;


    Robot *GetRobotAt(const Position &position) const;

    void AddCellStatus(const Position &position, const CellStatusEffect& status);
    void AddCellStatus(const Position& position, CellStatusType type);

    const std::vector<CellStatusEffect> &GetCellStatuses(const Position &position) const;

    void RemoveRandomStatusFromCell(const Position &position);

private:
    int size_;
    std::vector<std::vector<Cell>> cells_;
    static constexpr int kTeamSize = 3;
    static constexpr int kPlayerSpawnX = 2;
    static constexpr int kEnemySpawnOffsetX = 3;

};
