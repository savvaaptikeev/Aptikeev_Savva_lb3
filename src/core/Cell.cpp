#include "core/Cell.h"
#include <random>

Cell::Cell(bool passable, int difficulty)
        : passable_(passable), difficulty_(difficulty) {}

void Cell::AddStatus(const CellStatusEffect& status) {
    statuses_.push_back(status);
}

const std::vector<CellStatusEffect>& Cell::GetStatuses() const {
    return statuses_;
}

void Cell::RemoveRandomStatus() {
    if (statuses_.empty()) return;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, statuses_.size() - 1);

    int index = dis(gen);
    statuses_.erase(statuses_.begin() + index);
}
