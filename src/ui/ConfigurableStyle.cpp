#include "ui/ConfigurableStyle.h"

#include <cctype>
#include <fstream>
#include <map>
#include <sstream>
#include <string>

namespace {
    const std::map<std::string, ViewMode> kModes = {
        {"standard", ViewMode::kStandard}, {"highlight_enemies", ViewMode::kHighlightEnemies},
        {"highlight_impassable", ViewMode::kHighlightImpassable}, {"highlight_status", ViewMode::kHighlightStatus}
    };
    const std::map<std::string, CellVisual> kVisuals = {
        {"player", CellVisual::Player}, {"ally", CellVisual::Ally}, {"enemy", CellVisual::Enemy},
        {"wall", CellVisual::Wall}, {"normal", CellVisual::Normal}, {"heavy", CellVisual::Heavy},
        {"very_heavy", CellVisual::VeryHeavy}, {"status", CellVisual::Status}
    };
    const std::map<std::string, ConsoleColor> kColors = {
        {"default", ConsoleColor::Default}, {"red", ConsoleColor::Red}, {"green", ConsoleColor::Green},
        {"cyan", ConsoleColor::Cyan}, {"yellow", ConsoleColor::Yellow}, {"blue", ConsoleColor::Blue},
        {"magenta", ConsoleColor::Magenta}, {"white", ConsoleColor::White}
    };
}

ConfigurableStyle::ConfigurableStyle(const std::filesystem::path& path) : valid_(Load(path)) {}

CellStyle ConfigurableStyle::GetCellStyle(ViewMode mode, CellVisual visual) const {
    if (!valid_) return fallback_.GetCellStyle(mode, visual);
    return styles_[static_cast<std::size_t>(mode)][static_cast<std::size_t>(visual)];
}

bool ConfigurableStyle::Load(const std::filesystem::path& path) {
    std::ifstream input(path);
    if (!input) return false;

    std::array<std::array<bool, kVisualCount>, kModeCount> seen{};
    std::size_t entries = 0;
    std::string line;
    while (std::getline(input, line)) {
        std::istringstream row(line);
        std::string mode, visual, symbol, color, extra;
        if (!(row >> mode)) continue;
        if (!(row >> visual >> symbol >> color) || (row >> extra) || symbol.size() != 1
            || !std::isgraph(static_cast<unsigned char>(symbol[0]))) {
            return false;
        }
        const auto mode_it = kModes.find(mode);
        const auto visual_it = kVisuals.find(visual);
        const auto color_it = kColors.find(color);
        if (mode_it == kModes.end() || visual_it == kVisuals.end() || color_it == kColors.end()) return false;
        const auto m = static_cast<std::size_t>(mode_it->second);
        const auto v = static_cast<std::size_t>(visual_it->second);
        if (seen[m][v]) return false;
        seen[m][v] = true;
        styles_[m][v] = {symbol[0], color_it->second};
        ++entries;
    }
    return input.eof() && !input.bad() && entries == kModeCount * kVisualCount;
}
