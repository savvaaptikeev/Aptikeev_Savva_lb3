#pragma once

#include <cstddef>
#include <optional>

#include "GameMode.h"
#include "GameSession.h"
#include "GeneratorState.h"

class GameInterface {
public:
    virtual ~GameInterface() = default;

    virtual void Start() = 0;
    virtual const GameSession& GetSession() const = 0;
    virtual std::optional<LevelResult> GetResult() const = 0;
    virtual CommandResult Execute(Command& command) = 0;
    virtual bool SelectAbility(std::size_t index) = 0;
    virtual void ReturnToMenu() = 0;
    virtual void AdvanceLevel() = 0;
    virtual void SetLogger(Logger* logger) = 0;

    virtual GameMode GetMode() const = 0;
    virtual std::size_t GetLevelNumber() const = 0;
    virtual std::size_t GetLevelCount() const = 0;
    virtual std::optional<GeneratorState> GetGeneratorState() const = 0;
};
