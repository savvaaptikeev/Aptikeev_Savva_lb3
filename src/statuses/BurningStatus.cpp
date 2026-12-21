#include "statuses/BurningStatus.h"
#include "Robot.h"

BurningStatus::BurningStatus(int duration, int damage_per_turn)
        : duration_(duration), damage_per_turn_(damage_per_turn) {}

std::string BurningStatus::GetName() const {
    return "Burning";
}

void BurningStatus::MergeWith(const BurningStatus& other) {
    duration_ += other.duration_;
}

void BurningStatus::OnTurnEnd(Robot& target) {
    target.TakeDamage(damage_per_turn_);

    duration_--;
}

bool BurningStatus::IsExpired() const {
    return duration_ <= 0;
}
