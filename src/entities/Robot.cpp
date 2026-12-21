#include "../../include/entities/Robot.h"
#include "../../include/core/GameField.h"
#include <cmath>
#include <stdexcept>
#include <utility>

#include "logging/Logger.h"
Robot::Robot(int max_health, int max_energy, int attack,
             int required_experience,
             bool is_enemy, Position start_position)
        : max_health_(max_health),
          max_energy_(max_energy),
          health_(max_health),
          energy_(max_energy),
          attack_(attack),
          speed_(1),
          rank_(1),
          experience_(0),
          required_experience_(required_experience),
          is_enemy_(is_enemy),
          position_(start_position) {}

Robot::Robot(RobotState state)
    : max_health_(state.max_health), max_energy_(state.max_energy), health_(state.health),
      energy_(state.energy), attack_(state.attack), rank_(state.rank), experience_(state.experience),
      required_experience_(state.required_experience), is_enemy_(state.is_enemy), speed_(state.speed),
      pending_level_ups_(state.pending_level_ups), position_(state.position),
      abilities_(std::move(state.abilities)), statuses_(std::move(state.statuses)) {
    if (max_health_ <= 0 || health_ < 0 || health_ > max_health_
        || max_energy_ <= 0 || energy_ < 0 || energy_ > max_energy_
        || rank_ < 1 || rank_ > kMaxRank || speed_ != rank_ || attack_ <= 0
        || required_experience_ <= 0 || experience_ < 0 || experience_ >= required_experience_
        || pending_level_ups_ < 0 || pending_level_ups_ >= rank_) {
        throw std::runtime_error("invalid robot characteristics");
    }
}

RobotState Robot::GetState() const {
    return {position_, is_enemy_, health_, max_health_, energy_, max_energy_, attack_,
            rank_, speed_, experience_, required_experience_, pending_level_ups_, abilities_, statuses_};
}

void Robot::ApplyCellStatus(const CellStatusEffect& effect) {
    effect.Apply(statuses_);
}

void Robot::TakeDamage(int value) {
    const int actual_damage = statuses_.ModifyIncomingDamage(value);

    int new_health = health_ - actual_damage;
    if (new_health < 0) {
        health_ = 0;
        return;
    }
    health_ = new_health;
}
void Robot::Heal(int value) {
    if (!IsAlive()) {
        return;
    }
    int new_health = health_ + value;
    if (new_health > max_health_) {
        health_ = max_health_;
        return;
    }
    health_ = new_health;
}


bool Robot::ReduceEnergy(int value) {
    int new_energy = energy_ - value;
    if (new_energy < 0) {
        return false;
    }
    energy_ = new_energy;
    return true;
}


void Robot::IncreaseEnergy(int value) {
    int new_energy = energy_ + value;

    if (new_energy > max_energy_) {
        energy_ = max_energy_;
        return;
    }
    energy_ = new_energy;
}

void Robot::InitializeRank(int rank) {
    while (rank_ < rank && rank_ < kMaxRank) {
        LevelUp();
    }
    health_ = max_health_;
    energy_ = max_energy_;
    pending_level_ups_ = 0;
}

void Robot::PrepareForNextLevel(const Position& position) {
    SetPosition(position);
    energy_ = max_energy_;
    statuses_ = StatusCollection{};
}

void Robot::AddExperience() {
    if (rank_ >= kMaxRank) return;
    experience_ += kExperiencePerKill;
    while (experience_ >= required_experience_ && rank_ < kMaxRank) {
        experience_ -= required_experience_;
        LevelUp();
    }
}

void Robot::LevelUp() {
    max_health_ = static_cast<int>(std::round(max_health_ * kLevelUpAttackHealthEnergyBonus));
    max_energy_ = static_cast<int>(std::round(max_energy_ * kLevelUpAttackHealthEnergyBonus));
    attack_ = static_cast<int>(std::round(attack_ * kLevelUpAttackHealthEnergyBonus));
    required_experience_ = static_cast<int>(std::round(required_experience_ * kLevelUpRequiredExpMagnification));
    rank_ += 1;
    speed_ += 1;
    pending_level_ups_ += 1;
}

bool Robot::IsAlive() const{
    return health_ > 0;
}

void Robot::LogAction(Logger* logger, bool controlled, LogLevel level, std::string_view message) const {
    if (!logger || !logger->IsEnabled(level)) return;
    const char* actor = controlled ? "Player " : (is_enemy_ ? "Enemy " : "Ally ");
    logger->Write(level, actor + position_.ToString() + " " + std::string(message));
}

void Robot::InteractWith(Robot& other, Logger* logger, bool controlled) {
    if (other.is_enemy_ != is_enemy_) {
        if (ReduceEnergy(kEnergyForDamage)) {
            const int health_before = other.health_;
            other.TakeDamage(attack_);
            LogAction(logger, controlled, LogLevel::GameInfo, "attacked robot at " + other.position_.ToString()
                + " for " + std::to_string(health_before - other.health_) + " damage");
        } else {
            LogAction(logger, controlled, LogLevel::GameError, "not enough energy to attack robot at "
                + other.position_.ToString());
        }

        if (!other.IsAlive()) {
            const int previous_rank = rank_;
            AddExperience();
            if (rank_ != previous_rank) {
                LogAction(logger, controlled, LogLevel::GameInfo, "reached rank " + std::to_string(rank_));
            }
        }
    } else {
        if (ReduceEnergy(kEnergyForHeal)) {
            const int health_before = other.health_;
            other.Heal(kHealAmount);
            LogAction(logger, controlled, LogLevel::GameInfo, "healed robot at " + other.position_.ToString()
                + " for " + std::to_string(other.health_ - health_before) + " HP");
        } else {
            LogAction(logger, controlled, LogLevel::GameError, "not enough energy to heal robot at "
                + other.position_.ToString());
        }
    }
}

void Robot::AddAbility(std::shared_ptr<Ability> ability) {
    abilities_.push_back(ability);
}

const std::vector<std::shared_ptr<Ability>>& Robot::GetAbilities() const {
    return abilities_;
}

void Robot::AddStatus(const std::shared_ptr<BurningStatus>& status) {
    statuses_.Add(status);
}

void Robot::AddStatus(const std::shared_ptr<SlowingStatus>& status) {
    statuses_.Add(status);
}

void Robot::AddStatus(const std::shared_ptr<OverloadStatus>& status) {
    statuses_.Add(status);
}

void Robot::AddStatus(const std::shared_ptr<ShieldStatus>& status) {
    statuses_.Add(status);
}

void Robot::ProcessStatusesTurnEnd() {
    statuses_.OnTurnEnd(*this);
}

bool Robot::CanMove() const {
    return statuses_.CanMove();
}

bool Robot::CanUseAbility() const {
    return statuses_.CanUseAbility();
}

std::vector<std::string> Robot::GetStatusNames() const {
    return statuses_.GetNames();
}

void Robot::ConsumeOverload() {
    statuses_.ConsumeOverload();
}
