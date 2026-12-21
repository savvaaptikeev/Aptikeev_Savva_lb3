#pragma once

#include <memory>

#include "core/GameInterface.h"
#include "ui/InputHandler.h"
#include "ui/Renderer.h"

class SaveManager;
class Logger;

class GameController {
public:
    GameController(InputHandler& input, Renderer& renderer, const ControlConfig& config,
                   const SaveManager& saves, Logger& logger)
        : input_(input), renderer_(renderer), config_(config), saves_(saves), logger_(logger) {}

    LevelResult Play(std::shared_ptr<GameInterface>& game);
    bool LoadGame(std::shared_ptr<GameInterface>& game);
    std::optional<int> ReadChoice(int minimum, int maximum);
    void ShowLoggingWarning();

private:
    void SaveGame(const GameInterface& game) const;
    void ChooseAbility(std::shared_ptr<GameInterface>& game);
    void Draw(const GameSession& session) const;
    std::shared_ptr<Command> ReadCommand(const GameSession& session, CommandType& type);
    std::optional<Position> ReadTarget(const GameSession& session, CommandType type);

    InputHandler& input_;
    Renderer& renderer_;
    const ControlConfig& config_;
    const SaveManager& saves_;
    Logger& logger_;
    bool logging_warning_shown_ = false;
};
