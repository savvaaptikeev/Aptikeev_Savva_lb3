#pragma once
#include "Status.h"

class OverloadStatus : public Status {
public:
    explicit OverloadStatus(bool expired = false);

    std::string GetName() const override;
    void OnTurnEnd(Robot& target) override;
    bool IsExpired() const override;
    void Expire();
private:
    bool is_expired_;
};
