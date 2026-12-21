#include "ui/Renderer.h"

#include <iostream>

#include "commands/Command.h"
#include "core/GameField.h"
#include "entities/Robot.h"
#include "logging/Logger.h"
#include "ui/ControlConfig.h"

CellVisual Renderer::IdentifyCell(const GameField& field, const Position& position,
                                  const Robot* controlled_robot) {
    if (const Robot* robot = field.GetRobotAt(position)) {
        if (robot == controlled_robot) return CellVisual::Player;
        return robot->IsEnemy() ? CellVisual::Enemy : CellVisual::Ally;
    }
    if (!field.IsPassable(position)) return CellVisual::Wall;
    if (!field.GetCellStatuses(position).empty()) return CellVisual::Status;
    switch (field.GetDifficulty(position)) {
        case 1: return CellVisual::Normal;
        case 2: return CellVisual::Heavy;
        case 3: return CellVisual::VeryHeavy;
        default: return CellVisual::Status;
    }
}

const char* Renderer::ColorName(ConsoleColor color) {
    constexpr const char* names[] = {"Default", "Red", "Green", "Cyan", "Yellow", "Blue", "Magenta", "White"};
    return names[static_cast<std::size_t>(color)];
}

const char* Renderer::AnsiColor(ConsoleColor color) {
    constexpr const char* codes[] = {"\033[0m", "\033[91m", "\033[92m", "\033[96m",
                                  "\033[93m", "\033[94m", "\033[95m", "\033[97m"};
    return codes[static_cast<std::size_t>(color)];
}

void Renderer::ChangeViewMode() {
    switch (view_mode_) {
        case ViewMode::kStandard:
            view_mode_ = ViewMode::kHighlightEnemies;
            break;
        case ViewMode::kHighlightEnemies:
            view_mode_ = ViewMode::kHighlightImpassable;
            break;
        case ViewMode::kHighlightImpassable:
            view_mode_ = ViewMode::kHighlightStatus;
            break;
        case ViewMode::kHighlightStatus:
        case ViewMode::Count:
            view_mode_ = ViewMode::kStandard;
            break;
    }
}

std::string Renderer::GetViewModeName() const {
    switch (view_mode_) {
        case ViewMode::kStandard:            return "Standard";
        case ViewMode::kHighlightEnemies:
            return std::string("Highlight Enemies (") + ColorName(GetCellStyle(view_mode_, CellVisual::Enemy).color) + ")";
        case ViewMode::kHighlightImpassable:
            return std::string("Highlight Impassable (") + ColorName(GetCellStyle(view_mode_, CellVisual::Wall).color) + ")";
        case ViewMode::kHighlightStatus:
            return std::string("Highlight Status Cells (") + ColorName(GetCellStyle(view_mode_, CellVisual::Status).color) + ")";
        case ViewMode::Count: break;
    }
    return "Unknown";
}

void Renderer::Draw(const GameField &field,
                    const std::list<Robot> &robots,
                    const Robot *controlled_robot) const {
    const int size = field.GetSize();

    std::cout << "=== VIEW MODE: " << GetViewModeName() << " ===\n";

    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            const auto visual = IdentifyCell(field, Position(x, y), controlled_robot);
            const auto style = GetCellStyle(view_mode_, visual);
            std::cout << AnsiColor(style.color) << style.symbol << "\033[0m ";
        }
        std::cout << '\n';
    }

    std::cout << "--- Team ---\n";
    for (const auto &robot: robots) {
        if (robot.IsEnemy()) continue;
        if (!robot.IsAlive()) continue;

        const auto visual = (&robot == controlled_robot) ? CellVisual::Player : CellVisual::Ally;
        std::cout << '[' << GetCellStyle(view_mode_, visual).symbol << "] ";

        std::cout << "HP: " << robot.GetHealth()
                  << "/" << robot.GetMaxHealth()
                  << "  Energy: " << robot.GetEnergy()
                  << "/" << robot.GetMaxEnergy()
                  << "  Speed: " << robot.GetSpeed();

        const auto player_statuses = robot.GetStatusNames();
        if (!player_statuses.empty()) {
            std::cout << " | Statuses: ";
            for (const auto& name : player_statuses) {
                std::cout << "[" << name << "] ";
            }
        }
        std::cout << '\n';
    }
}

void Renderer::ResetViewMode() {
    view_mode_ = ViewMode::kStandard;
}

void Renderer::ShowMainMenu() const {
    std::cout << "\n=== MAIN MENU ===\n"
                 "1. New game\n"
                 "2. Load game\n"
                 "3. Exit\n"
                 "4. Logging\n";
}

void Renderer::ShowGameModes() const {
    std::cout << "\n=== SELECT GAME MODE ===\n"
                 "1. Fixed levels\n"
                 "2. Random levels\n"
                 "3. Endless mode\n";
}

void Renderer::ShowLoggingMenu(const Logger& logger) const {
    std::cout << "\n=== LOGGING ===\n";
    for (int i = 0; i < 4; ++i) {
        const auto level = static_cast<LogLevel>(i);
        std::cout << i + 1 << ". " << Logger::GetLevelName(level)
                  << (logger.IsEnabled(level) ? " [on]\n" : " [off]\n");
    }
    std::cout << "5. Enable all\n6. Disable all\n7. Back\n";
}

void Renderer::ShowNumberPrompt(int minimum, int maximum) const {
    std::cout << "Enter choice (" << minimum << "-" << maximum << "): ";
}

void Renderer::ShowControls(const ControlConfig& config) const {
    std::cout << "Move(" << config.GetKey(CommandType::MoveUp) << '/'
              << config.GetKey(CommandType::MoveLeft) << '/'
              << config.GetKey(CommandType::MoveDown) << '/'
              << config.GetKey(CommandType::MoveRight) << ") | '"
              << config.GetKey(CommandType::AreaDamage) << "'Area | '"
              << config.GetKey(CommandType::RangedStrike) << "'Ranged | '"
              << config.GetKey(CommandType::Heal) << "'Heal | '"
              << config.GetKey(CommandType::Teleport) << "'Teleport | '"
              << config.GetKey(CommandType::SwitchView) << "'View | '"
              << config.GetKey(CommandType::Save) << "'Save | '"
              << config.GetKey(CommandType::Load) << "'Load | '"
              << config.GetKey(CommandType::Quit) << "'Quit: ";
}

void Renderer::ShowDirectionPrompt(const ControlConfig& config) const {
    std::cout << "Direction (" << config.GetKey(CommandType::MoveUp) << '/'
              << config.GetKey(CommandType::MoveLeft) << '/'
              << config.GetKey(CommandType::MoveDown) << '/'
              << config.GetKey(CommandType::MoveRight) << "): ";
}

void Renderer::ShowDistancePrompt() const {
    std::cout << "Distance (1-5): ";
}

void Renderer::ShowTargets(const std::vector<const Robot*>& targets) const {
    std::cout << "Select target:\n";
    for (std::size_t i = 0; i < targets.size(); ++i) {
        const Robot& target = *targets[i];
        const Position position = target.GetPosition();
        std::cout << i + 1 << ". " << (target.IsEnemy() ? "Enemy" : "Ally")
                  << " [HP: " << target.GetHealth() << "/" << target.GetMaxHealth() << "]"
                  << " at (" << position.GetX() << ", " << position.GetY() << ")\n";
    }
    std::cout << "0. Cancel\nChoice: ";
}

void Renderer::ShowAbilityChoices(const std::vector<AbilityChoice>& choices, bool initial) const {
    std::cout << (initial ? "=== Choose your starting ability ===\n" : "\n=== LEVEL UP! ===\n");
    for (std::size_t i = 0; i < choices.size(); ++i) {
        const auto& choice = choices[i];
        const auto name = choice.ability->GetName();
        std::cout << i + 1 << ". ";
        if (!initial) std::cout << (choice.upgrade ? "Upgrade " : "Learn ");
        std::cout << name;
        if (initial) {
            if (name == "Area Strike") std::cout << " (Damage all robots in radius 1)";
            if (name == "Ranged Strike") std::cout << " (Damage one enemy in radius 3)";
            if (name == "Heal (Self)") std::cout << " (Restore your health)";
            if (name == "Teleport") std::cout << " (Move up to 5 cells)";
        }
        std::cout << '\n';
    }
    std::cout << choices.size() + 1 << ". Save game\n"
              << choices.size() + 2 << ". Load game\n";
}

void Renderer::ShowAbilitySelection(const AbilityChoice& choice) const {
    std::cout << (choice.upgrade ? "Upgraded " : "Learned ") << choice.ability->GetName() << "!\n";
}

void Renderer::ShowCommandResult(CommandType type, CommandResult result) const {
    switch (result) {
        case CommandResult::AbilityNotFound:
            std::cout << "You don't have the " << Command::GetAbilityName(type) << " ability!\n";
            break;
        case CommandResult::Overloaded:
            ShowMessage("You are Overloaded! Ability failed.");
            break;
        case CommandResult::InvalidTarget:
            ShowMessage(type == CommandType::RangedStrike
                        ? "No valid enemy target in range (radius 3)." : "Invalid direction or distance.");
            break;
        case CommandResult::Cancelled:
            ShowMessage("Action cancelled.");
            break;
        case CommandResult::ReturnToMenu:
            break;
        case CommandResult::Success:
            switch (type) {
                case CommandType::AreaDamage: ShowMessage("Area strike executed! All nearby robots took damage."); break;
                case CommandType::RangedStrike: ShowMessage("Ranged strike successful!"); break;
                case CommandType::Heal: ShowMessage("Healed successfully!"); break;
                case CommandType::Teleport: ShowMessage("Teleported successfully!"); break;
                default: break;
            }
            break;
        case CommandResult::ActionFailed:
            switch (type) {
                case CommandType::AreaDamage: ShowMessage("Not enough energy for Area Strike."); break;
                case CommandType::RangedStrike: ShowMessage("Not enough energy or target invalid."); break;
                case CommandType::Heal: ShowMessage("Not enough energy or health is full."); break;
                case CommandType::Teleport: ShowMessage("Teleport failed (blocked, out of range, or not enough energy)."); break;
                default: break;
            }
            break;
    }
}

void Renderer::ShowMessage(const std::string& message) const {
    std::cout << message << '\n';
}

void Renderer::ShowGameResult(bool victory) const {
    ShowMessage(victory ? "Victory!" : "Defeat!");
}

void Renderer::ShowQuit() const {
    ShowMessage("You quit.");
}
