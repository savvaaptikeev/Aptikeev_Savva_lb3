#pragma once
#include "Status.h"

class BurningStatus : public Status {
public:
    BurningStatus(int duration, int damage_per_turn);

    std::string GetName() const override;
    void MergeWith(const BurningStatus& other);
    void OnTurnEnd(Robot& target) override;
    bool IsExpired() const override;
    int GetDuration() const { return duration_; }
    int GetDamagePerTurn() const { return damage_per_turn_; }
private:
    int duration_;
    int damage_per_turn_;
};
