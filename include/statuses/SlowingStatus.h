#pragma once
#include "Status.h"

class SlowingStatus : public Status {
public:
    explicit SlowingStatus(int duration = 1);
    int GetDuration() const { return duration_; }

    std::string GetName() const override;

    void MergeWith(const SlowingStatus&);

    void OnTurnEnd(Robot& target) override;

    bool IsExpired() const override;


private:
    int duration_;
};
