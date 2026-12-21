#include "core/ProceduralLevels.h"

#include <algorithm>
#include <stdexcept>

namespace {
    constexpr int kMaxProceduralRank = 8;
    constexpr int kExtraStatusCellsPerLevel = 2;
}

ProceduralLevels::ProceduralLevels(const GeneratorState& state)
    : size_(state.size), status_cells_(state.status_cells), field_generator_(state.field_random) {
    if (size_ < GameField::kMinSize || size_ > GameField::kMaxSize
        || status_cells_ < 0 || status_cells_ > size_ * size_) {
        throw std::runtime_error("invalid procedural generator state");
    }
}

LevelData ProceduralLevels::GenerateLevel(std::size_t number) {
    LevelData level(size_);
    level.player_spawns = level.field.GetPlayerSpawnPositions();
    level.enemy_spawns = level.field.GetEnemySpawnPositions();
    const auto rank = static_cast<int>(std::min(number, std::size_t{kMaxProceduralRank}));
    level.enemy_ranks.assign(level.enemy_spawns.size(), rank);

    auto protected_positions = level.player_spawns;
    protected_positions.insert(protected_positions.end(), level.enemy_spawns.begin(), level.enemy_spawns.end());

    if (number == 1) {
        status_cells_ = 0;
    } else if (number <= kMaxProceduralRank) {
        status_cells_ += kExtraStatusCellsPerLevel;
    }
    const int actual_status_cells = field_generator_.GenerateField(
        level.field, protected_positions, status_cells_);
    if (number < kMaxProceduralRank) {
        status_cells_ = actual_status_cells;
    }
    return level;
}
