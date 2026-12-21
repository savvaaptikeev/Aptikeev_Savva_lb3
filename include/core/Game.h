#pragma once

#include <cstddef>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>

#include "GameInterface.h"
#include "logging/Logger.h"

template <class LevelGenerator>
class Game : public GameInterface {
public:
    explicit Game(LevelGenerator generator) : generator_(std::move(generator)) {}

    Game(LevelGenerator generator, std::size_t level, std::shared_ptr<GameSession> session)
        : generator_(std::move(generator)), current_level_(level), session_(std::move(session)) {
        if (!session_ || !generator_.HasLevel(level) || session_->GetPhase() == SessionPhase::Finished
            || (session_->GetPhase() == SessionPhase::InitialAbility && level != 1)) {
            throw std::runtime_error("invalid active game");
        }
    }

    GameMode GetMode() const override { return LevelGenerator::kMode; }
    std::size_t GetLevelNumber() const override { return current_level_; }
    std::size_t GetLevelCount() const override { return LevelGenerator::kLevelCount; }
    std::optional<GeneratorState> GetGeneratorState() const override { return generator_.GetState(); }

    void Start() override {
        current_level_ = 1;
        session_.reset();
        result_.reset();
        StartLevel();
    }

    const GameSession& GetSession() const override {
        if (!session_) throw std::logic_error("game has no active session");
        return *session_;
    }
    std::optional<LevelResult> GetResult() const override { return result_; }

    CommandResult Execute(Command& command) override {
        return session_ && !result_ ? session_->Execute(command) : CommandResult::ActionFailed;
    }

    bool SelectAbility(std::size_t index) override {
        return session_ && !result_ && session_->SelectAbility(index);
    }

    void SetLogger(Logger* logger) override {
        logger_ = logger;
        if (session_) session_->SetLogger(logger);
    }

    void ReturnToMenu() override { result_ = LevelResult::ReturnToMenu; }

    void AdvanceLevel() override {
        if (!session_ || result_) return;
        const auto level_result = session_->GetResult();
        if (!level_result) return;
        if (*level_result != LevelResult::Victory) {
            result_ = level_result;
            return;
        }

        if (current_level_ < std::numeric_limits<std::size_t>::max()) {
            ++current_level_;
        }
        StartLevel();
    }

private:
    void StartLevel() {
        if (generator_.HasLevel(current_level_)) {
            const bool advancing = static_cast<bool>(session_);
            auto next = std::make_shared<GameSession>(
                generator_.GenerateLevel(current_level_), session_.get());
            next->SetLogger(logger_);
            session_ = std::move(next);
            if (advancing && logger_) {
                logger_->Write(LogLevel::GameInfo, "Advanced to level " + std::to_string(current_level_));
            }
        } else {
            result_ = LevelResult::Victory;
        }
    }

    LevelGenerator generator_;
    Logger* logger_ = nullptr;
    std::size_t current_level_ = 1;
    std::shared_ptr<GameSession> session_;
    std::optional<LevelResult> result_;
};
