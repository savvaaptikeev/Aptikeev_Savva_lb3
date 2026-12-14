#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include "AbilityChoice.h"
#include "LevelData.h"
#include "LevelResult.h"
#include "SessionPhase.h"
#include "commands/Command.h"
#include "entities/RobotAI.h"
#include "entities/RobotManager.h"

class GameSession {
public:
    explicit GameSession(LevelData level, GameSession* previous = nullptr);
    GameSession(GameField field, std::vector<RobotState> robots, std::size_t controlled_index,
                SessionPhase phase, const std::mt19937& ai_state);
    GameSession(const GameSession&) = delete;
    GameSession& operator=(const GameSession&) = delete;

    const GameField& GetField() const { return board_; }
    const std::mt19937& GetAIRandomState() const { return ai_.GetRandomState(); }
    const std::list<Robot>& GetRobots() const { return robot_manager_.GetAll(); }
    const Robot* GetControlled() const { return robot_manager_.GetControlled(); }
    SessionPhase GetPhase() const { return phase_; }
    std::optional<LevelResult> GetResult() const { return result_; }
    const std::vector<AbilityChoice>& GetAbilityChoices() const { return choices_; }
    std::vector<const Robot*> GetRangedTargets() const;
    CommandResult CheckAbility(CommandType type) const;

    void SetLogger(Logger* logger) { robot_manager_.SetLogger(logger); }
    CommandResult Execute(Command& command);
    bool SelectAbility(std::size_t index);

private:
    void TakeAlliesTurn();
    void TakeEnemiesTurn();
    void AddLearningChoices(const Robot& player);
    void BuildUpgradeChoices(const Robot& player);
    void PrepareUpgradeOrFinishTurn();
    void FinishTurn();
    void CheckLevelResult();

    static constexpr int kEnergyRestorePerTurn = 5;

    GameField board_;
    RobotManager robot_manager_;
    RobotAI ai_;
    SessionPhase phase_ = SessionPhase::Command;
    std::optional<LevelResult> result_;
    std::vector<AbilityChoice> choices_;
};
