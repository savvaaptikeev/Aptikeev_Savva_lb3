#pragma once
#include "Ability.h"

class HealAbility : public Ability {
public:
    HealAbility();
    bool Use(const AbilityRequest& request) override;
    int GetEnergyCost() const override;
    std::string GetName() const override;
    AbilityType GetType() const override { return AbilityType::Heal; }
    int GetUpgradeLevel() const override { return level_; }
    bool CanBeUpgraded() const override;
    void Upgrade() override;

private:
    int heal_amount_;
    int energy_cost_;
    int level_;
};
