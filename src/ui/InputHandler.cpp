#include "ui/InputHandler.h"

#include <algorithm>
#include <iostream>
#include <limits>

#include "commands/AreaDamageCommand.h"
#include "commands/HealCommand.h"
#include "commands/MoveCommand.h"
#include "commands/QuitCommand.h"
#include "commands/RangedStrikeCommand.h"
#include "commands/TeleportCommand.h"
#include "ui/ControlConfig.h"

InputHandler::InputHandler(const ControlConfig& config) : InputHandler(std::cin, config) {}

CommandType InputHandler::ReadAction() {
    char key;
    return input_ >> key ? config_.GetAction(key) : CommandType::Quit;
}

std::optional<int> InputHandler::ReadNumber() {
    int value;
    if (input_ >> value) return value;
    if (!IsClosed()) {
        input_.clear();
        input_.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return std::nullopt;
}

bool InputHandler::IsClosed() const {
    return input_.bad() || (input_.eof() && input_.fail());
}

std::optional<Position> InputHandler::GetTeleportTarget(Position origin, CommandType direction, int distance) const {
    distance = std::clamp(distance, 1, 5);
    switch (direction) {
        case CommandType::MoveUp: return Position(origin.GetX(), origin.GetY() - distance);
        case CommandType::MoveDown: return Position(origin.GetX(), origin.GetY() + distance);
        case CommandType::MoveLeft: return Position(origin.GetX() - distance, origin.GetY());
        case CommandType::MoveRight: return Position(origin.GetX() + distance, origin.GetY());
        default: return std::nullopt;
    }
}

std::shared_ptr<Command> InputHandler::MakeCommand(CommandType type, std::optional<Position> target) const {
    switch (type) {
        case CommandType::MoveUp: return std::make_shared<MoveCommand>(Direction::kUp);
        case CommandType::MoveDown: return std::make_shared<MoveCommand>(Direction::kDown);
        case CommandType::MoveLeft: return std::make_shared<MoveCommand>(Direction::kLeft);
        case CommandType::MoveRight: return std::make_shared<MoveCommand>(Direction::kRight);
        case CommandType::AreaDamage: return std::make_shared<AreaDamageCommand>();
        case CommandType::RangedStrike: return std::make_shared<RangedStrikeCommand>(target);
        case CommandType::Heal: return std::make_shared<HealCommand>();
        case CommandType::Teleport: return std::make_shared<TeleportCommand>(target);
        case CommandType::Quit: return std::make_shared<QuitCommand>();
        default: return {};
    }
}
