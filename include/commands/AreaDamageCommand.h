#pragma once

#include "Command.h"

class AreaDamageCommand : public Command {
public:
    CommandResult Execute(RobotManager& manager) override;
};
