
#include "Robot.h"
#include "statuses/SlowingStatus.h"

SlowingStatus::SlowingStatus(int duration) : duration_(duration) {}

std::string SlowingStatus::GetName() const {
    return "Slowing";
}

void SlowingStatus::MergeWith(const SlowingStatus&) {
    duration_ += 1;
}

void SlowingStatus::OnTurnEnd(Robot& target) {
    (void)target;
    duration_--;
}

bool SlowingStatus::IsExpired() const {
    return duration_ <= 0;
}
