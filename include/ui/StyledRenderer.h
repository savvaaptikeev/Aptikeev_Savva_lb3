#pragma once

#include <utility>

#include "Renderer.h"

template <class Style>
class StyledRenderer : public Renderer {
public:
    explicit StyledRenderer(Style style = Style{}) : style_(std::move(style)) {}
    bool IsStyleValid() const override { return style_.IsValid(); }

private:
    CellStyle GetCellStyle(ViewMode mode, CellVisual visual) const override {
        return style_.GetCellStyle(mode, visual);
    }

    Style style_;
};
