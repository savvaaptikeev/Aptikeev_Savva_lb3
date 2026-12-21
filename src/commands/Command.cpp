#include "commands/Command.h"

#include "abilities/AbilityRequest.h"
#include "entities/RobotManager.h"

std::string_view Command::GetAbilityName(CommandType type) {
    switch (type) {
        case CommandType::AreaDamage: return "Area Strike";
        case CommandType::RangedStrike: return "Ranged Strike";
        case CommandType::Heal: return "Heal (Self)";
        case CommandType::Teleport: return "Teleport";
        default: return {};
    }
}

Ability* Command::FindAbility(const Robot& robot, CommandType type) {
    const auto name = GetAbilityName(type);
    for (const auto& ability : robot.GetAbilities()) {
        if (ability->GetName() == name) return ability.get();
    }
    return nullptr;
}

CommandResult Command::CheckAbility(const Robot* caster, CommandType type) {
    if (!caster) return CommandResult::ActionFailed;
    if (!caster->CanUseAbility()) return CommandResult::Overloaded;
    return FindAbility(*caster, type) ? CommandResult::Success : CommandResult::AbilityNotFound;
}

CommandResult Command::UseAbility(RobotManager& manager, CommandType type,
                                  std::optional<Position> target, CommandResult target_result,
                                  std::string_view target_reason) {
    Robot* caster = manager.GetControlled();
    if (!caster) return CommandResult::ActionFailed;
    if (!caster->CanUseAbility()) {
        caster->ConsumeOverload();
        manager.LogAbility(*caster, LogLevel::GameError, GetAbilityName(type), target, "blocked by overload");
        return CommandResult::Overloaded;
    }
    Ability* ability = FindAbility(*caster, type);
    if (!ability) {
        manager.LogAbility(*caster, LogLevel::GameError, GetAbilityName(type), target, "ability not learned");
        return CommandResult::AbilityNotFound;
    }
    if (target_result != CommandResult::Success) {
        if (target_result != CommandResult::Cancelled) {
            manager.LogAbility(*caster, LogLevel::GameError, GetAbilityName(type), target, target_reason);
        }
        return target_result;
    }
    return ability->Use(AbilityRequest(*caster, manager, target))
        ? CommandResult::Success : CommandResult::ActionFailed;
}
