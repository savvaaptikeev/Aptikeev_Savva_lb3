#include "statuses/OverloadStatus.h"
#include "Robot.h"

OverloadStatus::OverloadStatus(bool expired) : is_expired_(expired) {}

std::string OverloadStatus::GetName() const {
    return "Overload";
}

void OverloadStatus::OnTurnEnd(Robot& target) {
    (void)target;
}

bool OverloadStatus::IsExpired() const {
    return is_expired_;
}

void OverloadStatus::Expire() {
    is_expired_ = true;
}
