#include "statuses/StatusCollection.h"

namespace {
    bool EndsAfterTurn(Status& status, Robot& robot) {
        status.OnTurnEnd(robot);
        return status.IsExpired();
    }
}

void StatusCollection::Add(const std::shared_ptr<BurningStatus>& status) {
    if (!status) return;
    if (burning_) {
        burning_->MergeWith(*status);
    } else {
        burning_ = status;
    }
}

void StatusCollection::Add(const std::shared_ptr<SlowingStatus>& status) {
    if (!status) return;
    if (slowing_) {
        slowing_->MergeWith(*status);
    } else {
        slowing_ = status;
    }
}

void StatusCollection::Add(const std::shared_ptr<OverloadStatus>& status) {
    if (!overload_) {
        overload_ = status;
    }
}

void StatusCollection::Add(const std::shared_ptr<ShieldStatus>& status) {
    if (!status) return;
    if (shield_) {
        shield_->MergeWith(*status);
    } else {
        shield_ = status;
    }
}

void StatusCollection::OnTurnEnd(Robot& robot) {
    if (burning_ && EndsAfterTurn(*burning_, robot)) burning_.reset();
    if (slowing_ && EndsAfterTurn(*slowing_, robot)) slowing_.reset();
    if (overload_ && EndsAfterTurn(*overload_, robot)) overload_.reset();
    if (shield_ && EndsAfterTurn(*shield_, robot)) shield_.reset();
}

bool StatusCollection::CanMove() const {
    return !slowing_;
}

bool StatusCollection::CanUseAbility() const {
    return !overload_;
}

void StatusCollection::ConsumeOverload() {
    if (overload_) {
        overload_->Expire();
    }
}

int StatusCollection::ModifyIncomingDamage(int damage) {
    return shield_ ? shield_->ModifyIncomingDamage(damage) : damage;
}

std::vector<std::string> StatusCollection::GetNames() const {
    std::vector<std::string> names;
    const Status* statuses[] = {burning_.get(), slowing_.get(), overload_.get(), shield_.get()};
    for (const Status* status : statuses) {
        if (status) {
            names.push_back(status->GetName());
        }
    }
    return names;
}
