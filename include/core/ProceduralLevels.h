#pragma once

#include <cstddef>

#include "FieldGenerator.h"
#include "GeneratorState.h"
#include "LevelData.h"

class ProceduralLevels {
public:
    explicit ProceduralLevels(int size) : size_(size) {}
    explicit ProceduralLevels(const GeneratorState& state);
    GeneratorState GetState() const { return {size_, status_cells_, field_generator_.GetRandomState()}; }
    LevelData GenerateLevel(std::size_t number);

private:
    int size_;
    int status_cells_ = 0;
    FieldGenerator field_generator_;
};
