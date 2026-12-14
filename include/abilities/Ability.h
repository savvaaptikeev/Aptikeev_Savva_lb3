#pragma once

#include <string>
#include <string_view>

#include "logging/LogLevel.h"

#include "AbilityType.h"

class AbilityRequest;

class Ability {
public:
    virtual ~Ability() = default;

    virtual bool Use(const AbilityRequest& request) = 0;

    virtual int GetEnergyCost() const = 0;
    virtual std::string GetName() const = 0;
    virtual AbilityType GetType() const = 0;
    virtual int GetUpgradeLevel() const = 0;
    virtual bool CanBeUpgraded() const = 0;
    virtual void Upgrade() = 0;

protected:
    void LogUse(const AbilityRequest& request, LogLevel level, std::string_view reason = {}) const;
};
