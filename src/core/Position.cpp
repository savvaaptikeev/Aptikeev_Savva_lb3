#include "../../include/core/Position.h"

Position::Position(int x, int y) : x_(x), y_(y) {}

int Position::GetX() const { return x_; }

int Position::GetY() const { return y_; }

std::string Position::ToString() const {
    return "(" + std::to_string(x_) + ", " + std::to_string(y_) + ")";
}
