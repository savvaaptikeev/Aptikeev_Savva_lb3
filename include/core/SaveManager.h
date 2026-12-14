#pragma once

#include <filesystem>
#include <iosfwd>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "GameInterface.h"

class SaveManager {
public:
    explicit SaveManager(std::filesystem::path directory) : directory_(std::move(directory)) {}

    std::optional<std::string> Save(const GameInterface& game) const;
    std::shared_ptr<GameInterface> Load(std::string& error) const;

private:
    using StatusIds = std::map<const Status*, int>;

    void ReplaceSave(const std::string& contents) const;
    static void WriteGame(std::ostream& out, const GameInterface& game);
    static void RegisterStatus(CellStatusEffect effect, StatusIds& ids, std::vector<CellStatusEffect>& objects);
    static void RegisterRobotStatuses(const StatusCollection& statuses, StatusIds& ids,
                                      std::vector<CellStatusEffect>& objects);
    static void WriteStatus(std::ostream& out, const CellStatusEffect& effect, int id);
    static void WriteField(std::ostream& out, const GameField& field, const StatusIds& ids);
    static void WriteRobots(std::ostream& out, const GameSession& session, const StatusIds& ids);

    std::shared_ptr<GameInterface> ReadGame(std::istream& in) const;
    static std::string ReadToken(std::istream& in);
    static void Expect(std::istream& in, const char* expected);
    static std::size_t ReadSize(std::istream& in, std::size_t minimum, std::size_t maximum, const char* field);
    static int ReadInt(std::istream& in, int minimum, int maximum, const char* field);
    static std::mt19937 ReadEngine(std::istream& in);
    static CellStatusEffect ReadStatus(std::istream& in);
    static std::shared_ptr<Ability> ReadAbility(std::istream& in);
    static GameField ReadField(std::istream& in, int size, const std::vector<CellStatusEffect>& objects,
                               std::vector<bool>& referenced);
    static RobotState ReadRobot(std::istream& in, int size, const std::vector<CellStatusEffect>& objects,
                                std::vector<bool>& referenced);

    std::filesystem::path directory_;
};
