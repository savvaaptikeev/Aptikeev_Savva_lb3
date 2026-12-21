#pragma once

#include <list>
#include <string>
#include <vector>

#include "commands/CommandResult.h"
#include "commands/CommandType.h"
#include "core/AbilityChoice.h"
#include "CellStyle.h"
#include "ViewMode.h"

class ControlConfig;
class GameField;
class Robot;
class Position;
class Logger;

class Renderer {
public:
    virtual ~Renderer() = default;
    virtual bool IsStyleValid() const = 0;

    void Draw(const GameField& field, const std::list<Robot>& robots,
              const Robot* controlled_robot) const;

    void ShowMainMenu() const;
    void ShowGameModes() const;
    void ShowLoggingMenu(const Logger& logger) const;
    void ShowNumberPrompt(int minimum, int maximum) const;
    void ShowControls(const ControlConfig& config) const;
    void ShowDirectionPrompt(const ControlConfig& config) const;
    void ShowDistancePrompt() const;
    void ShowTargets(const std::vector<const Robot*>& targets) const;
    void ShowAbilityChoices(const std::vector<AbilityChoice>& choices, bool initial) const;
    void ShowAbilitySelection(const AbilityChoice& choice) const;
    void ShowCommandResult(CommandType type, CommandResult result) const;
    void ShowMessage(const std::string& message) const;
    void ShowGameResult(bool victory) const;
    void ShowQuit() const;

    void ChangeViewMode();
    void ResetViewMode();

private:
    virtual CellStyle GetCellStyle(ViewMode mode, CellVisual visual) const = 0;
    static CellVisual IdentifyCell(const GameField& field, const Position& position, const Robot* controlled_robot);
    static const char* ColorName(ConsoleColor color);
    static const char* AnsiColor(ConsoleColor color);
    std::string GetViewModeName() const;

    ViewMode view_mode_ = ViewMode::kStandard;
};
