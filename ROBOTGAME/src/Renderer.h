#pragma once
#include "LevelState.h"
#include "Palette.h"
#include <iosfwd>
#include <string_view>

class Renderer
{
	std::ostream& out;
	bool color;
	Palette palette;
	void printBorder(int width) const;
	void renderField(const GameField& field, int mode) const;

public:
	explicit Renderer(std::ostream& output, bool color);
	template<bool FromFile>
	bool setTheme(const std::filesystem::path& path)
	{
		return palette.initialize<FromFile>(path);
	}
	void render(const LevelState& state) const;
	void menu() const;
	void actionPrompt(std::string_view keys) const;
	void abilityChoices(const Robot* player = nullptr) const;
	void message(std::string_view text) const;
	void prompt(std::string_view text) const;
};
