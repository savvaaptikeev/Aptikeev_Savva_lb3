#include "../../include/abilities/TeleportAbility.h"
#include "abilities/AbilityRequest.h"

#include <cstdlib>
#include <algorithm>

TeleportAbility::TeleportAbility()
        : energy_cost_(25), level_(0) {}

bool TeleportAbility::Use(const AbilityRequest& request) {
    const auto& target_position = request.GetTarget();
    if (!target_position) {
        LogUse(request, LogLevel::GameError, "no destination");
        return false;
    }

    Robot& caster = request.GetCaster();
    AbilityContext& context = request.GetContext();
    const int target_x = target_position->GetX();
    const int target_y = target_position->GetY();
    Position current_pos = caster.GetPosition();

    int dx = std::abs(current_pos.GetX() - target_x);
    int dy = std::abs(current_pos.GetY() - target_y);
    int distance = std::max(dx, dy);

    if (distance > kMaxTeleportRadius) {
        LogUse(request, LogLevel::GameError, "destination out of range");
        return false;
    }

    if (!context.IsPassable(target_x, target_y)) {
        LogUse(request, LogLevel::GameError, "destination impassable or outside the field");
        return false;
    }

    if (context.GetRobotAt(target_x, target_y) != nullptr) {
        LogUse(request, LogLevel::GameError, "occupied destination");
        return false;
    }

    if (!caster.ReduceEnergy(energy_cost_)) {
        LogUse(request, LogLevel::GameError, "not enough energy");
        return false;
    }

    LogUse(request, LogLevel::GameInfo);
    context.TeleportRobot(caster, target_x, target_y);

    return true;
}

int TeleportAbility::GetEnergyCost() const {
    return energy_cost_;
}

std::string TeleportAbility::GetName() const {
    return "Teleport";
}

bool TeleportAbility::CanBeUpgraded() const {
    return energy_cost_ > 5;
}

void TeleportAbility::Upgrade() {
    if (CanBeUpgraded()) {
        energy_cost_ -= 5;
        level_++;
    }
}
