#pragma once
#include "GameSession.h"
#include "SaveReader.h"
#include <filesystem>
#include <ostream>

class GameSave
{
	void writeAbility(std::ostream& out, const Ability& ability) const;
	void writeStatus(std::ostream& out, const Status& status) const;
	void writeItem(std::ostream& out, const Item& item) const;
	void writeRobot(std::ostream& out, const LevelState& state, const Robot& robot) const;
	std::unique_ptr<Ability> readAbility(const SaveReader& reader) const;
	std::unique_ptr<Status> readStatus(const SaveReader& reader) const;
	std::unique_ptr<Item> readItem(const SaveReader& reader) const;
	std::unique_ptr<Robot> readRobot(const SaveReader& reader, LevelState& state, Faction faction) const;

public:
	void save(const std::filesystem::path& path, const GameSession& session) const;
	std::unique_ptr<LevelState> load(const std::filesystem::path& path, LevelMode& mode) const;
};
