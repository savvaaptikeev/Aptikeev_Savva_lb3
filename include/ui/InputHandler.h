#pragma once

#include <iosfwd>
#include <memory>
#include <optional>

#include "commands/Command.h"

class ControlConfig;

class InputHandler {
public:
    explicit InputHandler(const ControlConfig& config);
    InputHandler(std::istream& input, const ControlConfig& config)
        : input_(input), config_(config) {}

    CommandType ReadAction();
    std::optional<int> ReadNumber();
    bool IsClosed() const;
    std::optional<Position> GetTeleportTarget(Position origin, CommandType direction, int distance) const;
    std::shared_ptr<Command> MakeCommand(CommandType type, std::optional<Position> target = std::nullopt) const;

private:
    std::istream& input_;
    const ControlConfig& config_;
};
