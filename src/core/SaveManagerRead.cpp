#include "core/SaveManager.h"

#include <algorithm>
#include <charconv>
#include <iomanip>
#include <iterator>
#include <limits>
#include <set>
#include <sstream>
#include <stdexcept>

#include "abilities/AreaDamageAbility.h"
#include "abilities/HealAbility.h"
#include "abilities/RangedStrikeAbility.h"
#include "abilities/TeleportAbility.h"
#include "core/EndlessLevelGenerator.h"
#include "core/FixedLevelGenerator.h"
#include "core/Game.h"
#include "core/RandomLevelGenerator.h"

namespace {
    using RandomLevels = RandomLevelGenerator<3>;
    constexpr int kMaxInt = std::numeric_limits<int>::max();
}

std::string SaveManager::ReadToken(std::istream& in) {
    std::string token;
    if (!(in >> token)) throw std::runtime_error("incomplete save file");
    return token;
}

void SaveManager::Expect(std::istream& in, const char* expected) {
    if (ReadToken(in) != expected) {
        throw std::runtime_error(std::string("expected ") + expected);
    }
}

std::size_t SaveManager::ReadSize(std::istream& in, std::size_t minimum, std::size_t maximum, const char* field) {
    const auto token = ReadToken(in);
    std::size_t value;
    const auto end = token.data() + token.size();
    const auto parsed = std::from_chars(token.data(), end, value);
    if (parsed.ec != std::errc{} || parsed.ptr != end || value < minimum || value > maximum) {
        throw std::runtime_error(std::string("invalid ") + field);
    }
    return value;
}

int SaveManager::ReadInt(std::istream& in, int minimum, int maximum, const char* field) {
    const auto token = ReadToken(in);
    int value;
    const auto end = token.data() + token.size();
    const auto parsed = std::from_chars(token.data(), end, value);
    if (parsed.ec != std::errc{} || parsed.ptr != end || value < minimum || value > maximum) {
        throw std::runtime_error(std::string("invalid ") + field);
    }
    return value;
}

std::mt19937 SaveManager::ReadEngine(std::istream& in) {
    std::string text;
    in >> std::ws;
    if (in.peek() != '"' || !(in >> std::quoted(text)) || text.size() > 9000) {
        throw std::runtime_error("invalid random engine record");
    }

    std::istringstream words(text);
    bool nonzero = false;
    for (std::size_t i = 0; i < std::mt19937::state_size; ++i) {
        if (ReadSize(words, 0, std::mt19937::max(), "random engine word") != 0) nonzero = true;
    }
    std::ostringstream sample;
    sample << std::mt19937{};
    std::istringstream sample_words(sample.str());
    const auto count = std::distance(std::istream_iterator<std::string>(sample_words),
                                     std::istream_iterator<std::string>());
    if (count == std::mt19937::state_size + 1) {
        ReadSize(words, 0, std::mt19937::state_size, "random engine index");
    }
    words >> std::ws;
    if (!nonzero || !words.eof()) throw std::runtime_error("invalid random engine state");

    std::istringstream state(text);
    std::mt19937 engine;
    if (!(state >> engine)) throw std::runtime_error("cannot restore random engine");
    state >> std::ws;
    if (!state.eof()) throw std::runtime_error("extra random engine data");
    return engine;
}

CellStatusEffect SaveManager::ReadStatus(std::istream& in) {
    const auto name = ReadToken(in);
    if (name == "burning") {
        const int duration = ReadInt(in, -kMaxInt, kMaxInt, "burning duration");
        const int damage = ReadInt(in, 1, kMaxInt, "burning damage");
        return CellStatusEffect(std::make_shared<BurningStatus>(duration, damage));
    }
    if (name == "slowing") {
        return CellStatusEffect(std::make_shared<SlowingStatus>(
            ReadInt(in, -kMaxInt, kMaxInt, "slowing duration")));
    }
    if (name == "overload") {
        return CellStatusEffect(std::make_shared<OverloadStatus>(ReadInt(in, 0, 1, "overload flag") != 0));
    }
    if (name == "shield") {
        return CellStatusEffect(std::make_shared<ShieldStatus>(ReadInt(in, 0, kMaxInt, "shield amount")));
    }
    throw std::runtime_error("unknown status type");
}

std::shared_ptr<Ability> SaveManager::ReadAbility(std::istream& in) {
    const auto name = ReadToken(in);
    std::shared_ptr<Ability> ability;
    if (name == "area_damage") ability = std::make_shared<AreaDamageAbility>();
    else if (name == "ranged_strike") ability = std::make_shared<RangedStrikeAbility>();
    else if (name == "heal") ability = std::make_shared<HealAbility>();
    else if (name == "teleport") ability = std::make_shared<TeleportAbility>();
    else throw std::runtime_error("unknown ability type");

    const int upgrades = ReadInt(in, 0, kMaxInt, "ability upgrade level");
    for (int i = 0; i < upgrades; ++i) {
        if (!ability->CanBeUpgraded()) throw std::runtime_error("ability upgrade limit exceeded");
        ability->Upgrade();
    }
    return ability;
}

GameField SaveManager::ReadField(std::istream& in, int size, const std::vector<CellStatusEffect>& objects,
                                 std::vector<bool>& referenced) {
    GameField field(size);
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            Expect(in, "cell");
            const Position position(x, y);
            const bool passable = ReadInt(in, 0, 1, "cell passability") != 0;
            const int difficulty = ReadInt(in, 1, 3, "cell difficulty");
            const int count = ReadInt(in, 0, GameField::kMaxCellStatuses, "cell status count");
            if (!passable && count != 0) throw std::runtime_error("status on impassable cell");

            field.SetPassable(position, passable);
            field.SetDifficulty(position, difficulty);
            std::set<std::size_t> cell_refs;
            for (int i = 0; i < count; ++i) {
                const auto ref = ReadSize(in, 1, objects.size(), "cell status reference") - 1;
                if (!cell_refs.insert(ref).second) throw std::runtime_error("duplicate cell status reference");
                referenced[ref] = true;
                field.AddCellStatus(position, objects[ref]);
            }
        }
    }
    return field;
}

RobotState SaveManager::ReadRobot(std::istream& in, int size, const std::vector<CellStatusEffect>& objects,
                                 std::vector<bool>& referenced) {
    Expect(in, "robot");
    const int x = ReadInt(in, 0, size - 1, "robot x");
    const int y = ReadInt(in, 0, size - 1, "robot y");
    RobotState data{
        Position(x, y),
        ReadInt(in, 0, 1, "robot team") != 0,
        ReadInt(in, 0, kMaxInt, "health"),
        ReadInt(in, 1, kMaxInt, "maximum health"),
        ReadInt(in, 0, kMaxInt, "energy"),
        ReadInt(in, 1, kMaxInt, "maximum energy"),
        ReadInt(in, 1, kMaxInt, "attack"),
        ReadInt(in, 1, Robot::kMaxRank, "rank"),
        ReadInt(in, 1, Robot::kMaxRank, "speed"),
        ReadInt(in, 0, kMaxInt, "experience"),
        ReadInt(in, 1, kMaxInt, "required experience"),
        ReadInt(in, 0, Robot::kMaxRank - 1, "pending rank increases"),
        {},
        {}
    };

    Expect(in, "abilities");
    const int abilities = ReadInt(in, 0, 4, "ability count");
    std::set<AbilityType> types;
    for (int i = 0; i < abilities; ++i) {
        auto ability = ReadAbility(in);
        if (!types.insert(ability->GetType()).second) throw std::runtime_error("duplicate robot ability");
        data.abilities.push_back(std::move(ability));
    }

    Expect(in, "effects");
    const int effects = ReadInt(in, 0, 4, "robot status count");
    std::set<CellStatusType> status_types;
    for (int i = 0; i < effects; ++i) {
        const auto ref = ReadSize(in, 1, objects.size(), "robot status reference") - 1;
        if (!status_types.insert(objects[ref].GetType()).second) {
            throw std::runtime_error("duplicate robot status type");
        }
        referenced[ref] = true;
        objects[ref].Apply(data.statuses);
    }
    return data;
}

std::shared_ptr<GameInterface> SaveManager::ReadGame(std::istream& in) const {
    Expect(in, "MYGAME_SAVE");
    if (ReadInt(in, 0, kMaxInt, "format version") != 1) {
        throw std::runtime_error("unsupported save format version");
    }
    Expect(in, "game");
    const auto mode = ReadToken(in);
    std::size_t expected_count;
    if (mode == "fixed") expected_count = FixedLevelGenerator::kLevelCount;
    else if (mode == "random") expected_count = RandomLevels::kLevelCount;
    else if (mode == "endless") expected_count = EndlessLevelGenerator::kLevelCount;
    else throw std::runtime_error("unknown game mode");

    const auto level = ReadSize(in, 1, expected_count == 0 ? std::numeric_limits<std::size_t>::max()
                                                          : expected_count, "level number");
    ReadSize(in, expected_count, expected_count, "level count");
    const auto phase_name = ReadToken(in);
    SessionPhase phase;
    if (phase_name == "initial" && level == 1) phase = SessionPhase::InitialAbility;
    else if (phase_name == "command") phase = SessionPhase::Command;
    else if (phase_name == "upgrade") phase = SessionPhase::Upgrade;
    else throw std::runtime_error("invalid active session phase");

    Expect(in, "generator");
    std::optional<GeneratorState> generator;
    if (mode == "fixed") {
        Expect(in, "none");
    } else {
        const int size = ReadInt(in, GameField::kMinSize, GameField::kMaxSize, "generator size");
        const int count = ReadInt(in, 0, size * size, "generator status cell target");
        generator = GeneratorState{size, count, ReadEngine(in)};
    }
    Expect(in, "ai");
    const auto ai = ReadEngine(in);

    Expect(in, "statuses");
    constexpr int kMaxStatusObjects = GameField::kMaxSize * GameField::kMaxSize
        * (GameField::kMaxCellStatuses + 4);
    const int status_count = ReadInt(in, 0, kMaxStatusObjects, "status object count");
    std::vector<CellStatusEffect> objects;
    objects.reserve(status_count);
    for (int i = 1; i <= status_count; ++i) {
        Expect(in, "status");
        ReadInt(in, i, i, "status object identifier");
        objects.push_back(ReadStatus(in));
    }
    std::vector<bool> referenced(objects.size());

    Expect(in, "field");
    const int size = ReadInt(in, GameField::kMinSize, GameField::kMaxSize, "field size");
    if (generator && generator->size != size) throw std::runtime_error("field and generator size differ");
    auto field = ReadField(in, size, objects, referenced);

    Expect(in, "robots");
    const int count = ReadInt(in, 2, size * size, "robot count");
    const auto controlled = ReadSize(in, 1, count, "controlled robot index") - 1;
    std::vector<RobotState> robots;
    robots.reserve(count);
    for (int i = 0; i < count; ++i) robots.push_back(ReadRobot(in, size, objects, referenced));
    if (std::find(referenced.begin(), referenced.end(), false) != referenced.end()) {
        throw std::runtime_error("unreferenced status object");
    }
    Expect(in, "end");
    in >> std::ws;
    if (!in.eof()) throw std::runtime_error("extra data after the end of the save");

    auto session = std::make_shared<GameSession>(std::move(field), std::move(robots), controlled, phase, ai);
    if (mode == "fixed") {
        return std::make_shared<Game<FixedLevelGenerator>>(
            FixedLevelGenerator(directory_ / "levels"), level, std::move(session));
    }
    if (mode == "random") {
        return std::make_shared<Game<RandomLevels>>(RandomLevels(*generator), level, std::move(session));
    }
    return std::make_shared<Game<EndlessLevelGenerator>>(EndlessLevelGenerator(*generator), level, std::move(session));
}
