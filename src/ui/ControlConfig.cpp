#include "ui/ControlConfig.h"

#include <cctype>
#include <fstream>
#include <set>
#include <sstream>
#include <string>
#include <utility>

namespace {
    const std::map<std::string, std::pair<CommandType, char>> kBindings = {
        {"move_up", {CommandType::MoveUp, 'w'}},
        {"move_down", {CommandType::MoveDown, 's'}},
        {"move_left", {CommandType::MoveLeft, 'a'}},
        {"move_right", {CommandType::MoveRight, 'd'}},
        {"area_damage", {CommandType::AreaDamage, 'e'}},
        {"ranged_strike", {CommandType::RangedStrike, 'r'}},
        {"heal", {CommandType::Heal, 'f'}},
        {"teleport", {CommandType::Teleport, 't'}},
        {"switch_view", {CommandType::SwitchView, 'v'}},
        {"save", {CommandType::Save, 'k'}},
        {"load", {CommandType::Load, 'l'}},
        {"quit", {CommandType::Quit, 'q'}}
    };
}

ControlConfig::ControlConfig() {
    UseDefaults();
}

void ControlConfig::UseDefaults() {
    keys_.clear();
    for (const auto& binding : kBindings) {
        const auto& [type, key] = binding.second;
        keys_.emplace(key, type);
    }
}

bool ControlConfig::Load(const std::filesystem::path& path) {
    UseDefaults();
    std::ifstream input(path);
    if (!input) return false;

    std::map<char, CommandType> pending;
    std::set<CommandType> assigned;
    std::string line;
    while (std::getline(input, line)) {
        std::istringstream record(line);
        std::string name, key, extra;
        if (!(record >> name >> key) || key.size() != 1
            || !std::isgraph(static_cast<unsigned char>(key.front())) || (record >> extra)) {
            return false;
        }

        const auto binding = kBindings.find(name);
        if (binding == kBindings.end()) return false;

        const auto type = binding->second.first;
        if (!assigned.insert(type).second || !pending.emplace(key.front(), type).second) {
            return false;
        }
    }
    if (!input.eof() || input.bad() || pending.size() != kBindings.size()) return false;

    keys_ = std::move(pending);
    return true;
}

CommandType ControlConfig::GetAction(char key) const {
    const auto action = keys_.find(key);
    return action == keys_.end() ? CommandType::Unknown : action->second;
}

char ControlConfig::GetKey(CommandType type) const {
    for (const auto& [key, action] : keys_) {
        if (action == type) return key;
    }
    return '?';
}
