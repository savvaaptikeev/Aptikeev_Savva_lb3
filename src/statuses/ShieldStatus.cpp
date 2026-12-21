#include "statuses/ShieldStatus.h"
#include "Robot.h"

ShieldStatus::ShieldStatus(int shield_amount) : shield_amount_(shield_amount) {}

std::string ShieldStatus::GetName() const {
    return "Shield";
}

void ShieldStatus::MergeWith(const ShieldStatus& other) {
    shield_amount_ += other.shield_amount_;
}

void ShieldStatus::OnTurnEnd(Robot& target) {
    (void)target;
}

bool ShieldStatus::IsExpired() const {
    return shield_amount_ <= 0;
}


int ShieldStatus::ModifyIncomingDamage(int incoming_damage) {
    if (incoming_damage <= shield_amount_) {
        shield_amount_ -= incoming_damage;
        return 0;
    } else {
        int remaining_damage = incoming_damage - shield_amount_;
        shield_amount_ = 0;
        return remaining_damage;
    }
}
