#pragma once

#include "Command.h"

class HealCommand : public Command {
public:
    CommandResult Execute(RobotManager& manager) override;
};
