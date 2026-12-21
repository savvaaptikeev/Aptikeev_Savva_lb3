#include "../../include/core/FieldGenerator.h"

#include <algorithm>
#include <cstdlib>

FieldGenerator::FieldGenerator()
        : generator_(std::random_device{}()) {
}

int FieldGenerator::GenerateField(GameField& field, const std::vector<Position>& protected_positions,
                                  int min_status_cells) {
    MakeBorderWalls(field);
    GenerateRandomWalls(field, protected_positions);
    GenerateDifficulties(field, protected_positions);
    return GenerateStatuses(field, protected_positions, min_status_cells);
}

void FieldGenerator::MakeBorderWalls(GameField& field) {
    const int size = field.GetSize();

    for (int i = 0; i < size; ++i) {
        field.SetPassable(Position(i, 0), false);
        field.SetPassable(Position(i, size - 1), false);
        field.SetPassable(Position(0, i), false);
        field.SetPassable(Position(size - 1, i), false);
    }
}

void FieldGenerator::GenerateRandomWalls(
        GameField& field,
        const std::vector<Position>& protected_positions) {
    std::bernoulli_distribution dis(kWallProbability);
    const int size = field.GetSize();

    for (int y = 2; y < size - 2; ++y) {
        for (int x = 2; x < size - 2; ++x) {
            Position pos(x, y);
            if (IsNearProtected(pos, protected_positions)) continue;
            if (!dis(generator_)) continue;
            if (HasWallNeighbor(field, pos)) continue;
            field.SetPassable(pos, false);
        }
    }
}

void FieldGenerator::GenerateDifficulties(
        GameField& field,
        const std::vector<Position>& protected_positions) {
    std::bernoulli_distribution heavy_dis(kHeavyCellProbability);
    std::bernoulli_distribution very_heavy_dis(kVeryHeavyCellProbability);

    const int size = field.GetSize();

    for (int y = 2; y < size - 2; ++y) {
        for (int x = 2; x < size - 2; ++x) {
            Position pos(x, y);
            if (!field.IsPassable(pos)) continue;
            if (IsNearProtected(pos, protected_positions)) continue;

            if (very_heavy_dis(generator_)) {
                field.SetDifficulty(pos, kVeryHeavyCellDifficulty);
            } else if (heavy_dis(generator_)) {
                field.SetDifficulty(pos, kHeavyCellDifficulty);
            }
        }
    }
}

bool FieldGenerator::IsNearProtected(
        const Position& pos,
        const std::vector<Position>& protected_positions) const {
    for (const auto& p : protected_positions) {
        const int dx = std::abs(pos.GetX() - p.GetX());
        const int dy = std::abs(pos.GetY() - p.GetY());
        if (dx <= 1 && dy <= 1) {
            return true;
        }
    }
    return false;
}

bool FieldGenerator::HasWallNeighbor(const GameField& field,
                                     const Position& pos) const {
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue;
            Position neighbor(pos.GetX() + dx, pos.GetY() + dy);
            if (!field.IsPassable(neighbor)) {
                return true;
            }
        }
    }
    return false;
}

int FieldGenerator::GenerateStatuses(GameField& field, const std::vector<Position>& protected_positions,
                                     int min_status_cells) {
    std::bernoulli_distribution one_status(kOneStatusProbability);
    std::bernoulli_distribution two_statuses(kTwoStatusesProbability);
    constexpr CellStatusType types[] = {
        CellStatusType::Slowing, CellStatusType::Burning, CellStatusType::Overload, CellStatusType::Shield
    };
    std::uniform_int_distribution<> status_type(0, 3);

    int occupied_cells = 0;
    std::vector<Position> empty_cells;
    const int size = field.GetSize();
    for (int y = 2; y < size - 2; ++y) {
        for (int x = 2; x < size - 2; ++x) {
            const Position pos(x, y);
            if (!field.IsPassable(pos) || IsNearProtected(pos, protected_positions)) continue;

            int status_count = 0;
            if (two_statuses(generator_)) {
                status_count = 2;
            } else if (one_status(generator_)) {
                status_count = 1;
            }

            if (status_count == 0) {
                empty_cells.push_back(pos);
                continue;
            }

            ++occupied_cells;
            field.SetDifficulty(pos, 1);
            for (int i = 0; i < status_count; ++i) {
                field.AddCellStatus(pos, types[status_type(generator_)]);
            }
        }
    }
    if (occupied_cells < min_status_cells) {
        std::shuffle(empty_cells.begin(), empty_cells.end(), generator_);
        for (const auto& pos : empty_cells) {
            field.AddCellStatus(pos, types[status_type(generator_)]);
            field.SetDifficulty(pos, 1);
            if (++occupied_cells >= min_status_cells) break;
        }
    }
    return occupied_cells;
}
