#pragma once

#include <optional>

#include "core/Position.h"

class AbilityContext;
class Robot;

class AbilityRequest {
public:
    AbilityRequest(Robot& caster, AbilityContext& context,
                   std::optional<Position> target = std::nullopt)
        : caster_(caster), context_(context), target_(target) {}

    Robot& GetCaster() const { return caster_; }
    AbilityContext& GetContext() const { return context_; }
    const std::optional<Position>& GetTarget() const { return target_; }

private:
    Robot& caster_;
    AbilityContext& context_;
    std::optional<Position> target_;
};
