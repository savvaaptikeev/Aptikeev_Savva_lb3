#pragma once

#include <optional>
#include <string_view>

#include "CommandResult.h"
#include "CommandType.h"
#include "core/Position.h"

class Ability;
class Robot;
class RobotManager;

class Command {
public:
    virtual ~Command() = default;
    virtual CommandResult Execute(RobotManager& manager) = 0;

    static std::string_view GetAbilityName(CommandType type);
    static CommandResult CheckAbility(const Robot* caster, CommandType type);

protected:
    static CommandResult UseAbility(RobotManager& manager, CommandType type,
                                    std::optional<Position> target = std::nullopt,
                                    CommandResult target_result = CommandResult::Success,
                                    std::string_view target_reason = "invalid target");

private:
    static Ability* FindAbility(const Robot& robot, CommandType type);
};
