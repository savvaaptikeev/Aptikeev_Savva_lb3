#include "core/SaveManager.h"

#include <iomanip>
#include <sstream>
#include <stdexcept>

void SaveManager::RegisterStatus(CellStatusEffect effect, StatusIds& ids,
                                 std::vector<CellStatusEffect>& objects) {
    const auto id = static_cast<int>(objects.size()) + 1;
    if (ids.emplace(effect.GetStatus(), id).second) objects.push_back(std::move(effect));
}

void SaveManager::RegisterRobotStatuses(const StatusCollection& statuses, StatusIds& ids,
                                        std::vector<CellStatusEffect>& objects) {
    if (statuses.GetBurning()) RegisterStatus(CellStatusEffect(statuses.GetBurning()), ids, objects);
    if (statuses.GetSlowing()) RegisterStatus(CellStatusEffect(statuses.GetSlowing()), ids, objects);
    if (statuses.GetOverload()) RegisterStatus(CellStatusEffect(statuses.GetOverload()), ids, objects);
    if (statuses.GetShield()) RegisterStatus(CellStatusEffect(statuses.GetShield()), ids, objects);
}

void SaveManager::WriteStatus(std::ostream& out, const CellStatusEffect& effect, int id) {
    out << "status " << id << ' ';
    const auto& statuses = effect.GetStatuses();
    switch (effect.GetType()) {
        case CellStatusType::Burning:
            out << "burning " << statuses.GetBurning()->GetDuration() << ' '
                << statuses.GetBurning()->GetDamagePerTurn();
            break;
        case CellStatusType::Slowing:
            out << "slowing " << statuses.GetSlowing()->GetDuration();
            break;
        case CellStatusType::Overload:
            out << "overload " << statuses.GetOverload()->IsExpired();
            break;
        case CellStatusType::Shield:
            out << "shield " << statuses.GetShield()->GetAmount();
            break;
    }
    out << '\n';
}

void SaveManager::WriteField(std::ostream& out, const GameField& field, const StatusIds& ids) {
    const int size = field.GetSize();
    out << "field " << size << '\n';
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            const Position position(x, y);
            const auto& effects = field.GetCellStatuses(position);
            out << "cell " << field.IsPassable(position) << ' ' << field.GetDifficulty(position)
                << ' ' << effects.size();
            for (const auto& effect : effects) out << ' ' << ids.at(effect.GetStatus());
            out << '\n';
        }
    }
}

void SaveManager::WriteRobots(std::ostream& out, const GameSession& session, const StatusIds& ids) {
    const auto& robots = session.GetRobots();
    std::size_t controlled = 0;
    std::size_t index = 0;
    for (const auto& robot : robots) {
        if (&robot == session.GetControlled()) controlled = index + 1;
        ++index;
    }
    if (controlled == 0) throw std::runtime_error("no controlled robot to save");
    out << "robots " << robots.size() << ' ' << controlled << '\n';

    for (const auto& robot : robots) {
        const auto data = robot.GetState();
        out << "robot " << data.position.GetX() << ' ' << data.position.GetY() << ' ' << data.is_enemy
            << ' ' << data.health << ' ' << data.max_health
            << ' ' << data.energy << ' ' << data.max_energy << ' ' << data.attack
            << ' ' << data.rank << ' ' << data.speed << ' ' << data.experience
            << ' ' << data.required_experience << ' ' << data.pending_level_ups << '\n';

        out << "abilities " << data.abilities.size();
        for (const auto& ability : data.abilities) {
            switch (ability->GetType()) {
                case AbilityType::AreaDamage:   out << " area_damage"; break;
                case AbilityType::RangedStrike: out << " ranged_strike"; break;
                case AbilityType::Heal:         out << " heal"; break;
                case AbilityType::Teleport:     out << " teleport"; break;
            }
            out << ' ' << ability->GetUpgradeLevel();
        }
        const auto& statuses = data.statuses;
        int refs[4];
        int count = 0;
        if (statuses.GetBurning()) refs[count++] = ids.at(statuses.GetBurning().get());
        if (statuses.GetSlowing()) refs[count++] = ids.at(statuses.GetSlowing().get());
        if (statuses.GetOverload()) refs[count++] = ids.at(statuses.GetOverload().get());
        if (statuses.GetShield()) refs[count++] = ids.at(statuses.GetShield().get());
        out << "\neffects " << count;
        for (int i = 0; i < count; ++i) out << ' ' << refs[i];
        out << '\n';
    }
}

void SaveManager::WriteGame(std::ostream& out, const GameInterface& game) {
    if (game.GetResult()) throw std::runtime_error("the game has already ended");
    const auto& session = game.GetSession();
    if (session.GetPhase() == SessionPhase::Finished) {
        throw std::runtime_error("a finished level cannot be saved");
    }

    out << "MYGAME_SAVE 1\ngame ";
    switch (game.GetMode()) {
        case GameMode::Fixed:   out << "fixed"; break;
        case GameMode::Random:  out << "random"; break;
        case GameMode::Endless: out << "endless"; break;
    }
    out << ' ' << game.GetLevelNumber() << ' ' << game.GetLevelCount();
    switch (session.GetPhase()) {
        case SessionPhase::InitialAbility: out << " initial"; break;
        case SessionPhase::Command:        out << " command"; break;
        case SessionPhase::Upgrade:        out << " upgrade"; break;
        case SessionPhase::Finished:       break;
    }
    out << "\ngenerator ";
    if (const auto state = game.GetGeneratorState()) {
        std::ostringstream random;
        random << state->field_random;
        out << state->size << ' ' << state->status_cells << ' ' << std::quoted(random.str()) << '\n';
    } else {
        out << "none\n";
    }

    std::ostringstream ai;
    ai << session.GetAIRandomState();
    out << "ai " << std::quoted(ai.str()) << '\n';

    const auto& field = session.GetField();
    StatusIds ids;
    std::vector<CellStatusEffect> objects;
    for (int y = 0; y < field.GetSize(); ++y) {
        for (int x = 0; x < field.GetSize(); ++x) {
            for (const auto& effect : field.GetCellStatuses(Position(x, y))) {
                RegisterStatus(effect, ids, objects);
            }
        }
    }
    for (const auto& robot : session.GetRobots()) {
        RegisterRobotStatuses(robot.GetStatuses(), ids, objects);
    }
    out << "statuses " << objects.size() << '\n';
    for (std::size_t i = 0; i < objects.size(); ++i) {
        WriteStatus(out, objects[i], static_cast<int>(i + 1));
    }
    WriteField(out, field, ids);
    WriteRobots(out, session, ids);
    out << "end\n";
}
