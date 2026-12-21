#include "ui/MainMenu.h"

#include <stdexcept>

#include "core/EndlessLevelGenerator.h"
#include "core/FixedLevelGenerator.h"
#include "core/Game.h"
#include "core/RandomLevelGenerator.h"
#include "core/SaveManager.h"
#include "logging/Logger.h"
#include "ui/ControlConfig.h"
#include "ui/GameController.h"

void MainMenu::Run() const {
    if (!renderer_.IsStyleValid()) {
        const auto* message = "Invalid or missing visual.txt. Using standard styling.";
        logger_.Write(LogLevel::ProgramError, message);
        renderer_.ShowMessage(message);
    }
    ControlConfig config;
    if (!config.Load(data_directory_ / "controls.txt")) {
        const auto* message = "Invalid or missing controls.txt. Using default controls.";
        logger_.Write(LogLevel::ProgramError, message);
        renderer_.ShowMessage(message);
    }
    InputHandler input(config);
    const SaveManager saves(data_directory_);
    GameController controller(input, renderer_, config, saves, logger_);
    while (true) {
        controller.ShowLoggingWarning();
        renderer_.ShowMainMenu();
        const auto action = controller.ReadChoice(1, 4);
        if (!action || *action == 3) break;
        if (*action == 4) {
            ConfigureLogging(controller);
            continue;
        }
        try {
            std::shared_ptr<GameInterface> game;
            if (*action == 2) {
                if (!controller.LoadGame(game)) continue;
            } else {
                renderer_.ShowGameModes();
                const auto mode = controller.ReadChoice(1, 3);
                if (!mode) break;
                if (*mode == 1) {
                    game = std::make_shared<Game<FixedLevelGenerator>>(FixedLevelGenerator(data_directory_ / "levels"));
                } else {
                    renderer_.ShowMessage("Enter field size.");
                    const auto size = controller.ReadChoice(GameField::kMinSize, GameField::kMaxSize);
                    if (!size) break;
                    if (*mode == 2) {
                        game = std::make_shared<Game<RandomLevelGenerator<3>>>(RandomLevelGenerator<3>(*size));
                    } else {
                        game = std::make_shared<Game<EndlessLevelGenerator>>(EndlessLevelGenerator(*size));
                    }
                }
                game->SetLogger(&logger_);
                game->Start();
                const char* mode_name = *mode == 1 ? "fixed" : (*mode == 2 ? "random" : "endless");
                logger_.Write(LogLevel::ProgramInfo, std::string("New game started: ") + mode_name);
            }
            const auto result = controller.Play(game);
            if (result == LevelResult::ReturnToMenu) {
                logger_.Write(LogLevel::ProgramInfo, "Returned to main menu");
                renderer_.ShowQuit();
            } else {
                const bool victory = result == LevelResult::Victory;
                logger_.Write(LogLevel::ProgramInfo, victory ? "Game ended: victory" : "Game ended: defeat");
                renderer_.ShowGameResult(victory);
            }
        } catch (const std::runtime_error& error) {
            const auto message = std::string("Cannot start or continue the game: ") + error.what();
            logger_.Write(LogLevel::ProgramError, message);
            renderer_.ShowMessage(message);
        }
    }
    logger_.Write(LogLevel::ProgramInfo, "Program ended");
    controller.ShowLoggingWarning();
}

void MainMenu::ConfigureLogging(GameController& controller) const {
    while (true) {
        renderer_.ShowLoggingMenu(logger_);
        const auto choice = controller.ReadChoice(1, 7);
        if (!choice || *choice == 7) return;
        if (*choice >= 5) {
            logger_.SetAllEnabled(*choice == 5);
        } else {
            const auto level = static_cast<LogLevel>(*choice - 1);
            logger_.SetEnabled(level, !logger_.IsEnabled(level));
        }
    }
}
