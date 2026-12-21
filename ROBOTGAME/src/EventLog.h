#pragma once
#include <fstream>
#include <string>
#include <utility>

enum class Channel { Program = 1, Game = 2, ProgramError = 4, GameError = 8 };

class EventLog
{
	int mask = 0;
	std::ofstream info;
	std::ofstream errors;
	bool split = false;
	bool failed = false;

public:
	template<bool Separate>
	bool configure(int selection)
	{
		if (selection < 0 || selection > 15) return false;
		std::ofstream first, second;
		if (selection && (!Separate || (selection & 3)))
		{
			first.open(Separate ? "info.log" : "robotgame.log", std::ios::app);
			if (!first) return false;
		}
		if constexpr (Separate)
		{
			if (selection & 12)
			{
				second.open("errors.log", std::ios::app);
				if (!second) return false;
			}
		}
		info = std::move(first);
		errors = std::move(second);
		split = Separate;
		mask = selection;
		failed = false;
		return true;
	}

	bool hasFailed() const { return failed; }

	template<class... Parts>
	void write(Channel channel, const Parts&... parts)
	{
		if (!(mask & static_cast<int>(channel))) return;
		const bool error = channel == Channel::ProgramError || channel == Channel::GameError;
		auto& stream = split && error ? errors : info;
		switch (channel)
		{
			case Channel::Program: stream << "[PROGRAM] "; break;
			case Channel::Game: stream << "[GAME] "; break;
			case Channel::ProgramError: stream << "[PROGRAM ERROR] "; break;
			case Channel::GameError: stream << "[GAME ERROR] "; break;
		}
		(stream << ... << parts) << std::endl;
		if (!stream) { failed = true; mask = 0; }
	}
};
