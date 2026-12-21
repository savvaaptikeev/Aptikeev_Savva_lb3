#include "../../include/core/GameField.h"
#include <algorithm>
#include "../../include/entities/Robot.h"
#include "../../include/core/GameSession.h"

GameField::GameField(int size)
        : size_(std::clamp(size, kMinSize, kMaxSize)),
          cells_(size_, std::vector<Cell>(size_)) {
}

bool GameField::IsInside(const Position &position) const {
    if ((position.GetY() < size_) && (position.GetX() < size_) &&
        (position.GetY() >= 0) && (position.GetX() >= 0)) {
        return true;
    }
    return false;
}

bool GameField::IsPassable(const Position &position) const {
    int x = position.GetX();
    int y = position.GetY();
    if (!IsInside(position)) {
        return false;
    }

    if (!cells_[y][x].IsPassable()) {
        return false;
    }
    return true;
}

void GameField::SetPassable(const Position &position, bool value) {
    int x = position.GetX();
    int y = position.GetY();
    if (!IsInside(position)) { return; }
    cells_[y][x].SetPassable(value);
}

Robot *GameField::GetRobotAt(const Position &position) const {
    if (!IsInside(position)) {
        return nullptr;
    }
    return cells_[position.GetY()][position.GetX()].GetOccupant();
}

void GameField::MoveRobotOnField(Robot &robot, const Position &from, const Position &to) {
    cells_[from.GetY()][from.GetX()].SetOccupant(nullptr);
    cells_[to.GetY()][to.GetX()].SetOccupant(&robot);
    robot.SetPosition(to);
}

void GameField::PlaceRobot(Robot &robot) {
    Position pos = robot.GetPosition();

    if (!IsInside(pos)) {
        return;
    }
    if (!IsPassable(pos)) {
        return;
    }
    if (GetRobotAt(pos) != nullptr) {
        return;
    }

    cells_[pos.GetY()][pos.GetX()].SetOccupant(&robot);
}

std::vector<Position> GameField::GetPlayerSpawnPositions() const {
    const int middle_y = size_ / 2;
    const int start_y = middle_y - kTeamSize / 2;

    std::vector<Position> positions;

    for (int i = 0; i < kTeamSize; ++i) {
        positions.emplace_back(kPlayerSpawnX, start_y + i);
    }
    return positions;
}

std::vector<Position> GameField::GetEnemySpawnPositions() const {
    const int middle_y = size_ / 2;
    const int start_y = middle_y - kTeamSize / 2;
    const int enemy_x = size_ - kEnemySpawnOffsetX;

    std::vector<Position> positions;

    for (int i = 0; i < kTeamSize; ++i) {
        positions.emplace_back(enemy_x, start_y + i);
    }
    return positions;
}

void GameField::RemoveRobot(const Position &position) {
    if (!IsInside(position)) {
        return;
    }
    cells_[position.GetY()][position.GetX()].SetOccupant(nullptr);
}

int GameField::GetDifficulty(const Position &position) const {
    if (!IsInside(position)) {
        return 0;
    }
    return cells_[position.GetY()][position.GetX()].GetDifficulty();
}

void GameField::SetDifficulty(const Position &position, int value) {
    if (!IsInside(position)) {
        return;
    }
    cells_[position.GetY()][position.GetX()].SetDifficulty(value);
}

void GameField::AddCellStatus(const Position &position, const CellStatusEffect& status) {
    if (IsInside(position)) {
        cells_[position.GetY()][position.GetX()].AddStatus(status);
    }
}

void GameField::AddCellStatus(const Position& position, CellStatusType type) {
    switch (type) {
        case CellStatusType::Slowing:
            AddCellStatus(position, CellStatusEffect(std::make_shared<SlowingStatus>()));
            break;
        case CellStatusType::Burning:
            AddCellStatus(position, CellStatusEffect(std::make_shared<BurningStatus>(2, 10)));
            break;
        case CellStatusType::Overload:
            AddCellStatus(position, CellStatusEffect(std::make_shared<OverloadStatus>()));
            break;
        case CellStatusType::Shield:
            AddCellStatus(position, CellStatusEffect(std::make_shared<ShieldStatus>(15)));
            break;
    }
}

const std::vector<CellStatusEffect>& GameField::GetCellStatuses(const Position& position) const {
    static const std::vector<CellStatusEffect> empty;
    if (!IsInside(position)) return empty;
    return cells_[position.GetY()][position.GetX()].GetStatuses();
}

void GameField::RemoveRandomStatusFromCell(const Position& position) {
    if (IsInside(position)) {
        cells_[position.GetY()][position.GetX()].RemoveRandomStatus();
    }
}
