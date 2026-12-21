#pragma once

#include <list>
#include <optional>
#include <string_view>

#include "logging/LogLevel.h"
#include "../entities/Robot.h"

class AbilityContext {
public:
    virtual ~AbilityContext() = default;

    virtual Robot* GetRobotAt(int x, int y) = 0;

    virtual bool IsPassable(int x, int y) const = 0;

    virtual void TeleportRobot(Robot& robot, int x, int y) = 0;

    virtual const std::list<Robot>& GetAllRobots() const = 0;
    virtual void LogAbility(const Robot&, LogLevel, std::string_view, std::optional<Position>,
                            std::string_view = {}) const {}
};