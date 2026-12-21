#include "ui/GameController.h"

#include <utility>

#include "core/SaveManager.h"
#include "logging/Logger.h"

LevelResult GameController::Play(std::shared_ptr<GameInterface>& game) {
    renderer_.ResetViewMode();
    while (!game->GetResult()) {
        ShowLoggingWarning();
        const auto& session = game->GetSession();
        const auto phase = session.GetPhase();

        if (phase == SessionPhase::Finished) {
            if (session.GetResult() != LevelResult::ReturnToMenu) Draw(session);
            game->AdvanceLevel();
            renderer_.ResetViewMode();
        } else if (phase == SessionPhase::InitialAbility || phase == SessionPhase::Upgrade) {
            ChooseAbility(game);
        } else {
            Draw(session);
            CommandType type;
            auto command = ReadCommand(session, type);
            if (type == CommandType::Save) SaveGame(*game);
            else if (type == CommandType::Load) LoadGame(game);
            else renderer_.ShowCommandResult(type, game->Execute(*command));
        }
    }
    ShowLoggingWarning();
    return *game->GetResult();
}

void GameController::ShowLoggingWarning() {
    if (!logging_warning_shown_ && logger_.HasWriteFailed()) {
        logging_warning_shown_ = true;
        renderer_.ShowMessage("Cannot write log files. File logging has been disabled.");
    }
}

void GameController::SaveGame(const GameInterface& game) const {
    logger_.Write(LogLevel::ProgramInfo, "Saving game");
    if (const auto error = saves_.Save(game)) {
        const auto message = "Save failed: " + *error;
        logger_.Write(LogLevel::ProgramError, message);
        renderer_.ShowMessage(message);
    } else {
        logger_.Write(LogLevel::ProgramInfo, "Game saved.");
        renderer_.ShowMessage("Game saved.");
    }
}

bool GameController::LoadGame(std::shared_ptr<GameInterface>& game) {
    logger_.Write(LogLevel::ProgramInfo, "Loading game");
    std::string error;
    auto restored = saves_.Load(error);
    if (!restored) {
        const auto message = "Load failed: " + error;
        logger_.Write(LogLevel::ProgramError, message);
        renderer_.ShowMessage(message);
        return false;
    }

    restored->SetLogger(&logger_);
    game = std::move(restored);
    logger_.Write(LogLevel::ProgramInfo, "Game loaded at level " + std::to_string(game->GetLevelNumber()));
    renderer_.ResetViewMode();
    renderer_.ShowMessage("Game loaded.");
    return true;
}

void GameController::ChooseAbility(std::shared_ptr<GameInterface>& game) {
    const auto& session = game->GetSession();
    const bool initial = session.GetPhase() == SessionPhase::InitialAbility;
    const auto& choices = session.GetAbilityChoices();
    const int count = static_cast<int>(choices.size());
    renderer_.ShowAbilityChoices(choices, initial);
    const auto choice = ReadChoice(1, count + 2);
    if (!choice) {
        game->ReturnToMenu();
    } else if (*choice == count + 1) {
        SaveGame(*game);
    } else if (*choice == count + 2) {
        LoadGame(game);
    } else {
        const auto selection = choices[*choice - 1];
        if (game->SelectAbility(*choice - 1) && !initial) {
            renderer_.ShowAbilitySelection(selection);
        }
    }
}

std::optional<int> GameController::ReadChoice(int minimum, int maximum) {
    while (true) {
        renderer_.ShowNumberPrompt(minimum, maximum);
        auto number = input_.ReadNumber();
        if (number && *number >= minimum && *number <= maximum) return number;
        if (input_.IsClosed()) return std::nullopt;
        renderer_.ShowMessage("Invalid choice. Try again.");
    }
}

void GameController::Draw(const GameSession& session) const {
    renderer_.Draw(session.GetField(), session.GetRobots(), session.GetControlled());
}

std::shared_ptr<Command> GameController::ReadCommand(const GameSession& session, CommandType& type) {
    while (true) {
        renderer_.ShowControls(config_);
        type = input_.ReadAction();
        if (type == CommandType::Unknown) {
            renderer_.ShowMessage("Unknown command. Try again.");
        } else if (type == CommandType::SwitchView) {
            renderer_.ChangeViewMode();
            Draw(session);
        } else if (type == CommandType::Save || type == CommandType::Load) {
            return {};
        } else {
            auto target = ReadTarget(session, type);
            if (input_.IsClosed() && !target) type = CommandType::Quit;
            return input_.MakeCommand(type, target);
        }
    }
}

std::optional<Position> GameController::ReadTarget(const GameSession& session, CommandType type) {
    if (type != CommandType::RangedStrike && type != CommandType::Teleport) return std::nullopt;
    if (session.CheckAbility(type) != CommandResult::Success) return std::nullopt;

    if (type == CommandType::RangedStrike) {
        const auto targets = session.GetRangedTargets();
        if (targets.empty()) return std::nullopt;

        renderer_.ShowTargets(targets);
        const auto choice = input_.ReadNumber();
        if (!choice || *choice <= 0 || static_cast<std::size_t>(*choice) > targets.size()) {
            return std::nullopt;
        }
        return targets[*choice - 1]->GetPosition();
    }

    renderer_.ShowDirectionPrompt(config_);
    const auto direction = input_.ReadAction();
    if (input_.IsClosed() && direction == CommandType::Quit) return std::nullopt;
    renderer_.ShowDistancePrompt();
    const auto distance = input_.ReadNumber();
    if (!distance) return std::nullopt;
    return input_.GetTeleportTarget(session.GetControlled()->GetPosition(), direction, *distance);
}
