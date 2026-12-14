#pragma once

#include "CellStyle.h"
#include "ViewMode.h"

class StandardStyle {
public:
    CellStyle GetCellStyle(ViewMode mode, CellVisual visual) const;
    bool IsValid() const { return true; }
};
