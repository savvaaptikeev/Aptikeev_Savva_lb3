#pragma once

#include <vector>

#include "Command.h"

class RangedStrikeCommand : public Command {
public:
    explicit RangedStrikeCommand(std::optional<Position> target) : target_(target) {}
    CommandResult Execute(RobotManager& manager) override;

    static std::vector<const Robot*> GetTargets(const RobotManager& manager);

private:
    static bool IsValidTarget(const Robot& caster, const Robot& target);

    std::optional<Position> target_;
};
