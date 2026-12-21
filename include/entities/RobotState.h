#pragma once

#include <memory>
#include <vector>

#include "core/Position.h"
#include "statuses/StatusCollection.h"

class Ability;

struct RobotState {
    Position position;
    bool is_enemy;
    int health;
    int max_health;
    int energy;
    int max_energy;
    int attack;
    int rank;
    int speed;
    int experience;
    int required_experience;
    int pending_level_ups;
    std::vector<std::shared_ptr<Ability>> abilities;
    StatusCollection statuses;
};
