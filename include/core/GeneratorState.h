#pragma once

#include <random>

struct GeneratorState {
    int size;
    int status_cells;
    std::mt19937 field_random;
};
