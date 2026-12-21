#include "commands/MoveCommand.h"

#include "entities/RobotManager.h"

MoveCommand::MoveCommand(Direction direction) : direction_(direction) {}

CommandResult MoveCommand::Execute(RobotManager& manager) {
    Robot* robot = manager.GetControlled();
    if (robot && manager.MoveRobot(*robot, direction_)) {
        return CommandResult::Success;
    }
    return CommandResult::ActionFailed;
}
