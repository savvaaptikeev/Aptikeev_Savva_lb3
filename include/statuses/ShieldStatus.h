#pragma once
#include "Status.h"

class ShieldStatus : public Status {
public:
    ShieldStatus(int shield_amount);

    std::string GetName() const override;
    void MergeWith(const ShieldStatus& other);
    void OnTurnEnd(Robot& target) override;
    bool IsExpired() const override;
    int GetAmount() const { return shield_amount_; }
    int ModifyIncomingDamage(int incoming_damage);

private:
    int shield_amount_;
};
