#pragma once

#include <memory>

#include "statuses/StatusCollection.h"

class Robot;

enum class CellStatusType { Slowing, Burning, Overload, Shield };

class CellStatusEffect {
public:
    explicit CellStatusEffect(const std::shared_ptr<BurningStatus>& status);
    explicit CellStatusEffect(const std::shared_ptr<SlowingStatus>& status);
    explicit CellStatusEffect(const std::shared_ptr<OverloadStatus>& status);
    explicit CellStatusEffect(const std::shared_ptr<ShieldStatus>& status);

    const StatusCollection& GetStatuses() const { return status_; }
    const Status* GetStatus() const;
    CellStatusType GetType() const;
    void Apply(Robot& robot) const;
    void Apply(StatusCollection& collection) const;

private:
    StatusCollection status_;
};
