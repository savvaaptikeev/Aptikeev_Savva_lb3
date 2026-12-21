#pragma once
#include "Ability.h"

class RangedStrikeAbility : public Ability {
public:
    RangedStrikeAbility();
    bool Use(const AbilityRequest& request) override;
    int GetEnergyCost() const override;
    std::string GetName() const override;
    AbilityType GetType() const override { return AbilityType::RangedStrike; }
    int GetUpgradeLevel() const override { return level_; }
    bool CanBeUpgraded() const override;
    void Upgrade() override;

private:
    int damage_;
    int energy_cost_;
    int level_;
};
