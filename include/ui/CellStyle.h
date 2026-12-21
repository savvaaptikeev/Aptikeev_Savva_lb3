#pragma once

enum class CellVisual {
    Player, Ally, Enemy, Wall, Normal, Heavy, VeryHeavy, Status, Count
};

enum class ConsoleColor {
    Default, Red, Green, Cyan, Yellow, Blue, Magenta, White
};

struct CellStyle {
    char symbol;
    ConsoleColor color;
};
