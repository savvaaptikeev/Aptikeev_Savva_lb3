#pragma once

#include <vector>

#include "CellStatusEffect.h"

class Robot;

class Cell {
public:
    Cell(bool passable = true, int difficulty = 1);

    bool IsPassable() const { return passable_; }

    void SetPassable(bool value) { passable_ = value; }

    Robot *GetOccupant() const { return occupant_; }

    void SetOccupant(Robot *robot) { occupant_ = robot; }

    int GetDifficulty() const { return difficulty_; }

    void SetDifficulty(int value) { difficulty_ = value; }

    void AddStatus(const CellStatusEffect& status);

    const std::vector<CellStatusEffect> &GetStatuses() const;

    void RemoveRandomStatus();

private:
    bool passable_;
    int difficulty_;
    Robot *occupant_ = nullptr;
    std::vector<CellStatusEffect> statuses_;
};
