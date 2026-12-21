#pragma once

#include <random>
#include <vector>

#include "GameField.h"
#include "Position.h"

class FieldGenerator {
public:
    FieldGenerator();
    explicit FieldGenerator(const std::mt19937& state) : generator_(state) {}
    const std::mt19937& GetRandomState() const { return generator_; }

    int GenerateField(GameField& field, const std::vector<Position>& protected_positions,
                      int min_status_cells = 0);

private:
    static constexpr double kWallProbability = 0.15;
    static constexpr double kHeavyCellProbability = 0.10;
    static constexpr double kVeryHeavyCellProbability = 0.03;
    static constexpr int kHeavyCellDifficulty = 2;
    static constexpr int kVeryHeavyCellDifficulty = 3;
    static constexpr double kOneStatusProbability = 0.07;
    static constexpr double kTwoStatusesProbability = 0.03;

    int GenerateStatuses(GameField& field, const std::vector<Position>& protected_positions,
                         int min_status_cells);

    void MakeBorderWalls(GameField &field);

    void GenerateRandomWalls(GameField &field,
                             const std::vector<Position> &protected_positions);

    void GenerateDifficulties(GameField &field,
                              const std::vector<Position> &protected_positions);

    bool IsNearProtected(const Position &pos,
                         const std::vector<Position> &protected_positions) const;

    bool HasWallNeighbor(const GameField &field, const Position &pos) const;

    std::mt19937 generator_;
};