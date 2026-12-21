#pragma once

#include <vector>

#include "GameField.h"

struct LevelData {
    explicit LevelData(int size) : field(size) {}

    GameField field;
    std::vector<Position> player_spawns;
    std::vector<Position> enemy_spawns;
    std::vector<int> enemy_ranks;
};
