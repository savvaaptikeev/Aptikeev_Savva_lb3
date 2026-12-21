#pragma once

#include <cstddef>
#include <filesystem>
#include <iosfwd>
#include <optional>
#include <utility>

#include "GameMode.h"
#include "GeneratorState.h"
#include "LevelData.h"

class FixedLevelGenerator {
public:
    explicit FixedLevelGenerator(std::filesystem::path directory)
        : directory_(std::move(directory)) {}

    static constexpr GameMode kMode = GameMode::Fixed;
    static constexpr std::size_t kLevelCount = 3;

    std::optional<GeneratorState> GetState() const { return std::nullopt; }
    bool HasLevel(std::size_t number) const;
    LevelData GenerateLevel(std::size_t number) const;

private:
    static void ReadTerrain(std::istream& input, GameField& field);
    static CellStatusType ReadStatusType(std::istream& input);
    static LevelData ReadLevel(std::istream& input);

    std::filesystem::path directory_;
};
