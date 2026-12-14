#pragma once

#include <memory>
#include <string>
#include <vector>

#include "BurningStatus.h"
#include "OverloadStatus.h"
#include "ShieldStatus.h"
#include "SlowingStatus.h"

class StatusCollection {
public:
    void Add(const std::shared_ptr<BurningStatus>& status);
    void Add(const std::shared_ptr<SlowingStatus>& status);
    void Add(const std::shared_ptr<OverloadStatus>& status);
    void Add(const std::shared_ptr<ShieldStatus>& status);
    void OnTurnEnd(Robot& robot);
    bool CanMove() const;
    bool CanUseAbility() const;
    void ConsumeOverload();
    int ModifyIncomingDamage(int damage);
    std::vector<std::string> GetNames() const;
    const std::shared_ptr<BurningStatus>& GetBurning() const { return burning_; }
    const std::shared_ptr<SlowingStatus>& GetSlowing() const { return slowing_; }
    const std::shared_ptr<OverloadStatus>& GetOverload() const { return overload_; }
    const std::shared_ptr<ShieldStatus>& GetShield() const { return shield_; }

private:
    std::shared_ptr<BurningStatus> burning_;
    std::shared_ptr<SlowingStatus> slowing_;
    std::shared_ptr<OverloadStatus> overload_;
    std::shared_ptr<ShieldStatus> shield_;
};
