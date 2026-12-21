#pragma once

#include "Command.h"
#include "core/Direction.h"

class MoveCommand : public Command {
public:
    explicit MoveCommand(Direction direction);
    CommandResult Execute(RobotManager& manager) override;

private:
    Direction direction_;
};
