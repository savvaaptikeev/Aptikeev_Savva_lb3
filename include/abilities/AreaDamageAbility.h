#pragma once
#include "Ability.h"

class AreaDamageAbility : public Ability {
public:
    AreaDamageAbility();
    bool Use(const AbilityRequest& request) override;
    int GetEnergyCost() const override;
    std::string GetName() const override;
    AbilityType GetType() const override { return AbilityType::AreaDamage; }
    int GetUpgradeLevel() const override { return level_; }
    bool CanBeUpgraded() const override;
    void Upgrade() override;

private:
    int damage_;
    int radius_;
    int energy_cost_;
    int level_;
};
