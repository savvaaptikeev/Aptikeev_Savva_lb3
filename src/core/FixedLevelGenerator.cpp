#include "core/FixedLevelGenerator.h"

#include <fstream>
#include <stdexcept>
#include <string>

#include "entities/Robot.h"

bool FixedLevelGenerator::HasLevel(std::size_t number) const {
    return number >= 1 && number <= kLevelCount;
}

LevelData FixedLevelGenerator::GenerateLevel(std::size_t number) const {
    const auto path = directory_ / ("level" + std::to_string(number) + ".txt");
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Cannot open level: " + path.string());
    }
    try {
        return ReadLevel(input);
    } catch (const std::runtime_error& error) {
        throw std::runtime_error(path.string() + ": " + error.what());
    }
}

void FixedLevelGenerator::ReadTerrain(std::istream& input, GameField& field) {
    for (int y = 0; y < field.GetSize(); ++y) {
        std::string row;
        if (!(input >> row) || row.size() != static_cast<std::size_t>(field.GetSize())) {
            throw std::runtime_error("invalid terrain row " + std::to_string(y));
        }
        for (int x = 0; x < field.GetSize(); ++x) {
            const Position position(x, y);
            switch (row[x]) {
                case '#': field.SetPassable(position, false); break;
                case '.': break;
                case '2':
                case '3': field.SetDifficulty(position, row[x] - '0'); break;
                default: throw std::runtime_error("unknown terrain symbol");
            }
        }
    }
}

CellStatusType FixedLevelGenerator::ReadStatusType(std::istream& input) {
    std::string name;
    input >> name;
    if (name == "slowing") return CellStatusType::Slowing;
    if (name == "burning") return CellStatusType::Burning;
    if (name == "overload") return CellStatusType::Overload;
    if (name == "shield") return CellStatusType::Shield;
    throw std::runtime_error("unknown cell status");
}

LevelData FixedLevelGenerator::ReadLevel(std::istream& input) {
    int size;
    if (!(input >> size) || size < GameField::kMinSize || size > GameField::kMaxSize) {
        throw std::runtime_error("field size must be between 10 and 25");
    }

    LevelData level(size);
    ReadTerrain(input, level.field);
    std::vector<bool> occupied(size * size, false);
    bool has_player = false;

    std::string record;
    while (input >> record) {
        int x, y;
        if (!(input >> x >> y) || !level.field.IsPassable(Position(x, y))) {
            throw std::runtime_error("invalid position for " + record);
        }
        const Position position(x, y);
        if (record == "status") {
            if (level.field.GetCellStatuses(position).size() >= GameField::kMaxCellStatuses) {
                throw std::runtime_error("a cell can have at most two statuses");
            }
            level.field.AddCellStatus(position, ReadStatusType(input));
            continue;
        }

        if (occupied[y * size + x]) {
            throw std::runtime_error("two robots share a starting cell");
        }
        occupied[y * size + x] = true;
        if (record == "player") {
            if (has_player) {
                throw std::runtime_error("duplicate player start");
            }
            level.player_spawns.insert(level.player_spawns.begin(), position);
            has_player = true;
        } else if (record == "ally") {
            level.player_spawns.push_back(position);
        } else if (record == "enemy") {
            int rank;
            if (!(input >> rank) || rank < 1 || rank > Robot::kMaxRank) {
                throw std::runtime_error("invalid enemy rank");
            }
            level.enemy_spawns.push_back(position);
            level.enemy_ranks.push_back(rank);
        } else {
            throw std::runtime_error("unknown level record: " + record);
        }
    }
    if (input.bad() || !has_player || level.enemy_spawns.empty()) {
        throw std::runtime_error("level must contain one player and at least one enemy");
    }
    return level;
}
