#pragma once

#include <cstddef>
#include <optional>

#include "GameMode.h"
#include "ProceduralLevels.h"

template <std::size_t LevelCount>
class RandomLevelGenerator {
public:
    explicit RandomLevelGenerator(int size) : levels_(size) {}
    explicit RandomLevelGenerator(const GeneratorState& state) : levels_(state) {}

    static constexpr GameMode kMode = GameMode::Random;
    static constexpr std::size_t kLevelCount = LevelCount;

    std::optional<GeneratorState> GetState() const { return levels_.GetState(); }

    bool HasLevel(std::size_t number) const {
        return number >= 1 && number <= LevelCount;
    }

    LevelData GenerateLevel(std::size_t number) {
        return levels_.GenerateLevel(number);
    }

private:
    ProceduralLevels levels_;
};
