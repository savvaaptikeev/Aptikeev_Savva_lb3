#pragma once

#include <memory>
#include <string_view>
#include <vector>
#include "../commands/Command.h"
#include "../core/Position.h"
#include "../core/Direction.h"
#include "../abilities/Ability.h"
#include "RobotState.h"
#include "logging/LogLevel.h"

class GameField;
class Logger;
class CellStatusEffect;

class Robot {
public:
    Robot(int max_health, int max_energy, int attack, int required_experience, bool is_enemy, Position start_position);
    explicit Robot(RobotState state);
    RobotState GetState() const;
    const StatusCollection& GetStatuses() const { return statuses_; }
    void ApplyCellStatus(const CellStatusEffect& effect);


    int GetHealth() const { return health_; }

    int GetEnergy() const { return energy_; }

    int GetMaxHealth() const { return max_health_; }

    int GetMaxEnergy() const { return max_energy_; }

    bool IsEnemy() const { return is_enemy_; }

    void InteractWith(Robot& other, Logger* logger = nullptr, bool controlled = false);
    void LogAction(Logger* logger, bool controlled, LogLevel level, std::string_view message) const;

    bool IsAlive() const;

    void IncreaseEnergy(int value);

    Position GetPosition() const { return position_; }

    void SetPosition(const Position &position) { position_ = position; }

    int GetSpeed() const { return speed_; }
    void InitializeRank(int rank);
    void PrepareForNextLevel(const Position& position);
    static constexpr int kMaxRank = 30;

    void AddAbility(std::shared_ptr<Ability> ability);

    const std::vector<std::shared_ptr<Ability>> &GetAbilities() const;

    bool ReduceEnergy(int value);

    void Heal(int value);

    void TakeDamage(int value);

    int GetPendingLevelUps() const { return pending_level_ups_; }

    void DecreasePendingLevelUps() { pending_level_ups_--; }

    void AddStatus(const std::shared_ptr<BurningStatus>& status);
    void AddStatus(const std::shared_ptr<SlowingStatus>& status);
    void AddStatus(const std::shared_ptr<OverloadStatus>& status);
    void AddStatus(const std::shared_ptr<ShieldStatus>& status);

    void ProcessStatusesTurnEnd();

    bool CanMove() const;

    bool CanUseAbility() const;

    std::vector<std::string> GetStatusNames() const;

    void ConsumeOverload();
private:
    int max_health_;
    int max_energy_;
    int health_;
    int energy_;
    int attack_;
    int rank_;
    int experience_;
    int required_experience_;
    bool is_enemy_;
    int speed_;
    int pending_level_ups_ = 0;

    Position position_;
    std::vector<std::shared_ptr<Ability>> abilities_;

    static constexpr int kExperiencePerKill = 15;
    static constexpr int kEnergyForDamage = 15;
    static constexpr int kEnergyForHeal = 20;
    static constexpr double kLevelUpAttackHealthEnergyBonus = 1.1;
    static constexpr double kLevelUpRequiredExpMagnification = 1.5;
    static constexpr int kHealAmount = 20;

    void AddExperience();

    void LevelUp();

    StatusCollection statuses_;

};
