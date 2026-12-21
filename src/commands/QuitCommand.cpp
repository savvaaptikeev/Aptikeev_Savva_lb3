#include "commands/QuitCommand.h"

CommandResult QuitCommand::Execute(RobotManager&) {
    return CommandResult::ReturnToMenu;
}
