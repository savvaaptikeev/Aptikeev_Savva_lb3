#pragma once

#include <cstddef>
#include <optional>

#include "GameMode.h"
#include "ProceduralLevels.h"

class EndlessLevelGenerator {
public:
    explicit EndlessLevelGenerator(int size) : levels_(size) {}
    explicit EndlessLevelGenerator(const GeneratorState& state) : levels_(state) {}

    static constexpr GameMode kMode = GameMode::Endless;
    static constexpr std::size_t kLevelCount = 0;

    std::optional<GeneratorState> GetState() const { return levels_.GetState(); }

    bool HasLevel(std::size_t number) const { return number >= 1; }

    LevelData GenerateLevel(std::size_t number) {
        return levels_.GenerateLevel(number);
    }

private:
    ProceduralLevels levels_;
};
