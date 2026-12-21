#include "core/SaveManager.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <system_error>

namespace {
    constexpr std::size_t kMaxSaveBytes = 1024 * 1024;
}

std::optional<std::string> SaveManager::Save(const GameInterface& game) const {
    try {
        std::ostringstream stream;
        WriteGame(stream, game);
        auto contents = stream.str();
        if (!stream || contents.size() > kMaxSaveBytes) {
            throw std::runtime_error("save data exceeds the size limit");
        }
        ReplaceSave(contents);
        return std::nullopt;
    } catch (const std::exception& error) {
        return error.what();
    }
}

void SaveManager::ReplaceSave(const std::string& contents) const {
    for (int attempt = 0; attempt < 16; ++attempt) {
        const auto staging = directory_ / (".save-stage-" + std::to_string(attempt));
        if (!std::filesystem::create_directory(staging)) continue;

        const auto temporary = staging / "save.txt";
        try {
            std::ofstream out(temporary, std::ios::binary);
            if (!out) throw std::runtime_error("cannot open the temporary save file");
            out.write(contents.data(), static_cast<std::streamsize>(contents.size()));
            out.close();
            if (!out) throw std::runtime_error("cannot finish writing the save");
            std::filesystem::rename(temporary, directory_ / "save.txt");
        } catch (...) {
            std::error_code ignored;
            std::filesystem::remove(temporary, ignored);
            std::filesystem::remove(staging, ignored);
            throw;
        }

        std::error_code ignored;
        std::filesystem::remove(staging, ignored);
        return;
    }
    throw std::runtime_error("cannot reserve a temporary save location");
}

std::shared_ptr<GameInterface> SaveManager::Load(std::string& error) const {
    try {
        std::ifstream in(directory_ / "save.txt", std::ios::binary);
        if (!in) throw std::runtime_error("cannot open save.txt");

        std::string contents(kMaxSaveBytes + 1, '\0');
        in.read(contents.data(), static_cast<std::streamsize>(contents.size()));
        const auto length = static_cast<std::size_t>(in.gcount());
        if (in.bad() || (!in.eof() && length <= kMaxSaveBytes)) {
            throw std::runtime_error("cannot read save.txt");
        }
        if (length > kMaxSaveBytes) throw std::runtime_error("save file exceeds the size limit");
        contents.resize(length);

        std::istringstream snapshot(contents);
        auto game = ReadGame(snapshot);
        error.clear();
        return game;
    } catch (const std::exception& failure) {
        error = failure.what();
        return {};
    }
}
