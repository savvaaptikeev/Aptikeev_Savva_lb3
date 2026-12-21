#pragma once

#include <array>
#include <cstddef>
#include <filesystem>

#include "StandardStyle.h"

class ConfigurableStyle {
public:
    explicit ConfigurableStyle(const std::filesystem::path& path);
    CellStyle GetCellStyle(ViewMode mode, CellVisual visual) const;
    bool IsValid() const { return valid_; }

private:
    bool Load(const std::filesystem::path& path);

    static constexpr auto kModeCount = static_cast<std::size_t>(ViewMode::Count);
    static constexpr auto kVisualCount = static_cast<std::size_t>(CellVisual::Count);
    std::array<std::array<CellStyle, kVisualCount>, kModeCount> styles_{};
    StandardStyle fallback_;
    bool valid_;
};
