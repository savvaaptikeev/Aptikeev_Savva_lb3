#include "commands/RangedStrikeCommand.h"

#include <algorithm>
#include <cstdlib>

#include "entities/RobotManager.h"

bool RangedStrikeCommand::IsValidTarget(const Robot& caster, const Robot& target) {
    if (!target.IsAlive() || target.IsEnemy() == caster.IsEnemy()) return false;
    const auto start = caster.GetPosition();
    const auto end = target.GetPosition();
    const int dx = std::abs(start.GetX() - end.GetX());
    const int dy = std::abs(start.GetY() - end.GetY());
    return std::max(dx, dy) <= 3;
}

std::vector<const Robot*> RangedStrikeCommand::GetTargets(const RobotManager& manager) {
    std::vector<const Robot*> targets;
    const Robot* caster = manager.GetControlled();
    if (!caster) return targets;
    for (const auto& robot : manager.GetAll()) {
        if (IsValidTarget(*caster, robot)) targets.push_back(&robot);
    }
    return targets;
}

CommandResult RangedStrikeCommand::Execute(RobotManager& manager) {
    CommandResult target_result = CommandResult::InvalidTarget;
    if (!target_) {
        if (!GetTargets(manager).empty()) target_result = CommandResult::Cancelled;
    } else {
        const Robot* caster = manager.GetControlled();
        const Robot* target = manager.GetRobotAt(target_->GetX(), target_->GetY());
        if (caster && target && IsValidTarget(*caster, *target)) {
            target_result = CommandResult::Success;
        }
    }
    return UseAbility(manager, CommandType::RangedStrike, target_, target_result);
}
