#pragma once

#include <string>

class Position {
private:
    int x_;
    int y_;
public:
    Position(int x, int y);

    int GetX() const;

    int GetY() const;
    std::string ToString() const;

};

