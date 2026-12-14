#pragma once

#include <exception>
#include <filesystem>
#include <fstream>
#include <utility>

#include "Logger.h"

template <bool SeparateFiles>
class FileLogger : public Logger {
public:
    explicit FileLogger(std::filesystem::path directory) : directory_(std::move(directory)) {}

    void Write(LogLevel level, std::string_view message) override {
        if (failed_ || !IsEnabled(level)) return;
        try {
            std::ofstream output(directory_ / GetFileName(level), std::ios::app);
            if (output) {
                output << '[' << GetLevelName(level) << "] " << message << '\n';
                output.close();
            }
            if (!output) failed_ = true;
        } catch (const std::exception&) {
            failed_ = true;
        }
    }

    bool HasWriteFailed() const override { return failed_; }

private:
    static const char* GetFileName(LogLevel level) {
        if constexpr (SeparateFiles) {
            return level == LogLevel::ProgramInfo || level == LogLevel::GameInfo ? "info.log" : "errors.log";
        }
        return "game.log";
    }

    std::filesystem::path directory_;
    bool failed_ = false;
};
