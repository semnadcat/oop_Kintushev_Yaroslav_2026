#pragma once
#include "CommandInput.h"
#include "GameSave.h"
#include "Renderer.h"

class ConsoleApp
{
	std::filesystem::path assets;
	std::filesystem::path saveFile;
	CommandInput input;
	Renderer renderer;
	GameSave saves;
	EventLog log;
	bool settings();
	int choice(std::string_view prompt, int maximum);
	std::unique_ptr<GameSession> makeSession(LevelMode mode) const;
	bool load(std::unique_ptr<GameSession>& current);
	bool play(std::unique_ptr<GameSession>& current);
	bool prepare(Command& command, const Robot& player);

public:
	explicit ConsoleApp(std::filesystem::path assets);
	void run();
};
