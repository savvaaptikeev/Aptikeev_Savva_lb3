#include "logging/Logger.h"

#include <cstddef>

bool Logger::IsEnabled(LogLevel level) const {
    return enabled_[static_cast<std::size_t>(level)];
}

void Logger::SetEnabled(LogLevel level, bool enabled) {
    enabled_[static_cast<std::size_t>(level)] = enabled;
}

void Logger::SetAllEnabled(bool enabled) {
    enabled_.fill(enabled);
}

const char* Logger::GetLevelName(LogLevel level) {
    constexpr const char* names[] = {"PROGRAM_INFO", "GAME_INFO", "PROGRAM_ERROR", "GAME_ERROR"};
    return names[static_cast<std::size_t>(level)];
}
