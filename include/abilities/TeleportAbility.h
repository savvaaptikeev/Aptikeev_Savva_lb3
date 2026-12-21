#pragma once

#include "Ability.h"
#include "AbilityContext.h"

class TeleportAbility : public Ability {
public:
    TeleportAbility();

    bool Use(const AbilityRequest& request) override;

    int GetEnergyCost() const override;
    std::string GetName() const override;
    AbilityType GetType() const override { return AbilityType::Teleport; }
    int GetUpgradeLevel() const override { return level_; }
    bool CanBeUpgraded() const override;
    void Upgrade() override;

private:
    int energy_cost_;
    int level_;

    static constexpr int kMaxTeleportRadius = 5;
};
