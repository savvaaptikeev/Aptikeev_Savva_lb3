#include "commands/AreaDamageCommand.h"

CommandResult AreaDamageCommand::Execute(RobotManager& manager) {
    return UseAbility(manager, CommandType::AreaDamage);
}
