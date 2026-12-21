#pragma once

#include <filesystem>
#include <utility>

class Logger;
class Renderer;
class GameController;

class MainMenu {
public:
    MainMenu(std::filesystem::path data_directory, Renderer& renderer, Logger& logger)
        : data_directory_(std::move(data_directory)), renderer_(renderer), logger_(logger) {}

    void Run() const;

private:
    void ConfigureLogging(GameController& controller) const;

    std::filesystem::path data_directory_;
    Renderer& renderer_;
    Logger& logger_;
};
