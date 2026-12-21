#include "commands/TeleportCommand.h"

#include "entities/RobotManager.h"

CommandResult TeleportCommand::Execute(RobotManager& manager) {
    auto target_result = CommandResult::InvalidTarget;
    if (target_) {
        target_result = manager.IsPassable(target_->GetX(), target_->GetY())
            ? CommandResult::Success : CommandResult::ActionFailed;
    }
    const char* reason = "invalid direction or distance";
    if (target_ && target_result != CommandResult::Success) {
        reason = manager.IsInside(*target_) ? "impassable destination" : "destination outside the field";
    }
    return UseAbility(manager, CommandType::Teleport, target_, target_result, reason);
}
