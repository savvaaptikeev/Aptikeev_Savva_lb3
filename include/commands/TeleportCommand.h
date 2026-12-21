#pragma once

#include "Command.h"

class TeleportCommand : public Command {
public:
    explicit TeleportCommand(std::optional<Position> target) : target_(target) {}
    CommandResult Execute(RobotManager& manager) override;

private:
    std::optional<Position> target_;
};
