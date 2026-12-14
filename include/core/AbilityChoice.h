#pragma once

#include <memory>

class Ability;

struct AbilityChoice {
    std::shared_ptr<Ability> ability;
    bool upgrade;
};
