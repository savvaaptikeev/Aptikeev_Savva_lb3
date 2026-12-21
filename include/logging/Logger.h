#pragma once

#include <array>
#include <string_view>

#include "LogLevel.h"

class Logger {
public:
    virtual ~Logger() = default;
    virtual void Write(LogLevel level, std::string_view message) = 0;
    virtual bool HasWriteFailed() const = 0;

    bool IsEnabled(LogLevel level) const;
    void SetEnabled(LogLevel level, bool enabled);
    void SetAllEnabled(bool enabled);
    static const char* GetLevelName(LogLevel level);

private:
    std::array<bool, 4> enabled_{{true, true, true, true}};
};
