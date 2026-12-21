#include "core/CellStatusEffect.h"

#include <stdexcept>

#include "entities/Robot.h"

CellStatusEffect::CellStatusEffect(const std::shared_ptr<BurningStatus>& status) {
    if (!status) throw std::invalid_argument("missing burning status");
    status_.Add(status);
}

CellStatusEffect::CellStatusEffect(const std::shared_ptr<SlowingStatus>& status) {
    if (!status) throw std::invalid_argument("missing slowing status");
    status_.Add(status);
}

CellStatusEffect::CellStatusEffect(const std::shared_ptr<OverloadStatus>& status) {
    if (!status) throw std::invalid_argument("missing overload status");
    status_.Add(status);
}

CellStatusEffect::CellStatusEffect(const std::shared_ptr<ShieldStatus>& status) {
    if (!status) throw std::invalid_argument("missing shield status");
    status_.Add(status);
}

const Status* CellStatusEffect::GetStatus() const {
    if (status_.GetBurning()) return status_.GetBurning().get();
    if (status_.GetSlowing()) return status_.GetSlowing().get();
    if (status_.GetOverload()) return status_.GetOverload().get();
    return status_.GetShield().get();
}

CellStatusType CellStatusEffect::GetType() const {
    if (status_.GetBurning()) return CellStatusType::Burning;
    if (status_.GetSlowing()) return CellStatusType::Slowing;
    if (status_.GetOverload()) return CellStatusType::Overload;
    return CellStatusType::Shield;
}

void CellStatusEffect::Apply(Robot& robot) const {
    robot.ApplyCellStatus(*this);
}

void CellStatusEffect::Apply(StatusCollection& collection) const {
    if (status_.GetBurning()) collection.Add(status_.GetBurning());
    else if (status_.GetSlowing()) collection.Add(status_.GetSlowing());
    else if (status_.GetOverload()) collection.Add(status_.GetOverload());
    else collection.Add(status_.GetShield());
}
