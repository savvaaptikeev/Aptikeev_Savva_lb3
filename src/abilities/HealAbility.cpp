#include "../../include/abilities/HealAbility.h"
#include "abilities/AbilityRequest.h"
#include "../../include/entities/Robot.h"
#include "statuses/ShieldStatus.h"

HealAbility::HealAbility() : heal_amount_(20), energy_cost_(15), level_(0) {}

bool HealAbility::Use(const AbilityRequest& request) {
    Robot& caster = request.GetCaster();

    if (caster.ReduceEnergy(energy_cost_)) {
        int current_hp = caster.GetHealth();
        int max_hp = caster.GetMaxHealth();

        if (current_hp + heal_amount_ > max_hp) {
            int excess = (current_hp + heal_amount_) - max_hp;
            caster.AddStatus(std::make_shared<ShieldStatus>(excess));
        }

        caster.Heal(heal_amount_);
        LogUse(request, LogLevel::GameInfo);
        return true;
    }
    LogUse(request, LogLevel::GameError, "not enough energy");
    return false;
}

int HealAbility::GetEnergyCost() const {
    return energy_cost_;
}

std::string HealAbility::GetName() const {
    return "Heal (Self)";
}

bool HealAbility::CanBeUpgraded() const {
    return level_ < 2;
}

void HealAbility::Upgrade() {
    if (CanBeUpgraded()) {
        heal_amount_ += 15;
        level_++;
    }
}
