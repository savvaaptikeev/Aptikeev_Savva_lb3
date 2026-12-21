#include "ui/StandardStyle.h"

#include <cstddef>

CellStyle StandardStyle::GetCellStyle(ViewMode mode, CellVisual visual) const {
    constexpr char symbols[] = {'@', 'A', 'E', '#', '.', '~', '*', '?'};
    auto color = ConsoleColor::Default;
    if (visual == CellVisual::Player) {
        color = ConsoleColor::Green;
    } else if ((mode == ViewMode::kHighlightEnemies && visual == CellVisual::Enemy)
               || (mode == ViewMode::kHighlightImpassable && visual == CellVisual::Wall)) {
        color = ConsoleColor::Red;
    } else if (mode == ViewMode::kHighlightStatus && visual == CellVisual::Status) {
        color = ConsoleColor::Cyan;
    }
    return {symbols[static_cast<std::size_t>(visual)], color};
}
