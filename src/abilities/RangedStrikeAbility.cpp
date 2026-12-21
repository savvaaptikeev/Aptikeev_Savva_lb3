#include "RangedStrikeAbility.h"
#include "abilities/AbilityRequest.h"
#include "Robot.h"
#include "AbilityContext.h"
#include "Position.h"
#include "statuses/BurningStatus.h"
#include <cstdlib>
#include <algorithm>

RangedStrikeAbility::RangedStrikeAbility() : damage_(25), energy_cost_(20), level_(0) {}

bool RangedStrikeAbility::Use(const AbilityRequest& request) {
    const auto& target_position = request.GetTarget();
    if (!target_position) {
        LogUse(request, LogLevel::GameError, "no target");
        return false;
    }

    Robot& caster = request.GetCaster();
    AbilityContext& context = request.GetContext();
    const int target_x = target_position->GetX();
    const int target_y = target_position->GetY();
    Position pos = caster.GetPosition();

    int dx = std::abs(pos.GetX() - target_x);
    int dy = std::abs(pos.GetY() - target_y);
    if (std::max(dx, dy) > 3) {
        LogUse(request, LogLevel::GameError, "target out of range");
        return false;
    }

    Robot* target = context.GetRobotAt(target_x, target_y);

    if (!target || !target->IsAlive() || target->IsEnemy() == caster.IsEnemy()) {
        LogUse(request, LogLevel::GameError, "target is not a living opponent");
        return false;
    }
    if (!caster.ReduceEnergy(energy_cost_)) {
        LogUse(request, LogLevel::GameError, "not enough energy");
        return false;
    }
    target->TakeDamage(damage_);
    target->AddStatus(std::make_shared<BurningStatus>(3, 10));
    LogUse(request, LogLevel::GameInfo);
    return true;
}

int RangedStrikeAbility::GetEnergyCost() const { return energy_cost_; }
std::string RangedStrikeAbility::GetName() const { return "Ranged Strike"; }
bool RangedStrikeAbility::CanBeUpgraded() const { return level_ < 3; }
void RangedStrikeAbility::Upgrade() {
    if (CanBeUpgraded()) { damage_ += 15; level_++; }
}
