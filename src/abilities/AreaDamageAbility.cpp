#include "AreaDamageAbility.h"
#include "abilities/AbilityRequest.h"
#include "Robot.h"
#include "AbilityContext.h"
#include "Position.h"
#include "statuses/OverloadStatus.h"
#include <cstdlib>
#include <algorithm>

AreaDamageAbility::AreaDamageAbility()
        : damage_(15), radius_(1), energy_cost_(30), level_(0) {}

bool AreaDamageAbility::Use(const AbilityRequest& request) {
    Robot& caster = request.GetCaster();
    AbilityContext& context = request.GetContext();

    if (!caster.ReduceEnergy(energy_cost_)) {
        LogUse(request, LogLevel::GameError, "not enough energy");
        return false;
    }

    Position pos = caster.GetPosition();

    for (int dy = -radius_; dy <= radius_; ++dy) {
        for (int dx = -radius_; dx <= radius_; ++dx) {
            int check_x = pos.GetX() + dx;
            int check_y = pos.GetY() + dy;

            Robot* other = context.GetRobotAt(check_x, check_y);

            if (other != nullptr && other != &caster && other->IsAlive()) {
                other->TakeDamage(damage_);
                other->AddStatus(std::make_shared<OverloadStatus>());
            }
        }
    }
    LogUse(request, LogLevel::GameInfo);
    return true;
}

int AreaDamageAbility::GetEnergyCost() const { return energy_cost_; }
std::string AreaDamageAbility::GetName() const { return "Area Strike"; }
bool AreaDamageAbility::CanBeUpgraded() const { return radius_ < 3; }

void AreaDamageAbility::Upgrade() {
    if (CanBeUpgraded()) {
        radius_++;
        level_++;
    }
}
