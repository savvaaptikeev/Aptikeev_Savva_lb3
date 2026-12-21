#include "commands/HealCommand.h"

CommandResult HealCommand::Execute(RobotManager& manager) {
    return UseAbility(manager, CommandType::Heal);
}
