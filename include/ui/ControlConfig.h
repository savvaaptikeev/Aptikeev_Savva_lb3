#pragma once

#include <filesystem>
#include <map>

#include "commands/CommandType.h"

class ControlConfig {
public:
    ControlConfig();
    bool Load(const std::filesystem::path& path);
    CommandType GetAction(char key) const;
    char GetKey(CommandType type) const;

private:
    void UseDefaults();

    std::map<char, CommandType> keys_;
};
