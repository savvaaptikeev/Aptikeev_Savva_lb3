#pragma once

#include "Command.h"

class QuitCommand : public Command {
public:
    CommandResult Execute(RobotManager& manager) override;
};
