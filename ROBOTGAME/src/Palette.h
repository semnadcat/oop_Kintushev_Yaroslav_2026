#pragma once
#include <array>
#include <filesystem>
#include <fstream>
#include <string_view>
#include <utility>

class Palette
{
public:
	enum Entity { Player, Enemy, Wall, Factory, StatusCell, Cost2, Cost3, Floor, Fog };
	using Glyph = std::pair<char, int>;
	static constexpr std::array<std::string_view, 9> names{
		"player", "enemy", "wall", "factory", "status", "cost2", "cost3", "floor", "fog"
	};
private:
	std::array<std::array<Glyph, 9>, 4> table{};
public:
	template<bool FromFile>
	bool initialize(const std::filesystem::path& path)
	{
		constexpr std::string_view symbols = "PE#FS23.?";
		auto candidate = table;
		for (auto& row : candidate)
			for (std::size_t i = 0; i < row.size(); ++i) row[i] = {symbols[i], 0};
		candidate[1][Enemy].second = 31;
		candidate[2][Wall].second = candidate[2][Factory].second = 36;
		candidate[3][StatusCell].second = 33;
		if constexpr (FromFile)
		{
			std::ifstream file(path);
			std::string name, symbol;
			for (std::size_t index = 0; index < names.size(); ++index)
			{
				if (!(file >> name) || name != names[index]) return false;
				for (auto& row : candidate)
				{
					int color;
					if (!(file >> symbol >> color) || symbol.size() != 1 ||
						symbol[0] < '!' || symbol[0] > '~' ||
						(color != 0 && (color < 30 || color > 37) && (color < 90 || color > 97)))
						return false;
					row[index] = {symbol.front(), color};
				}
			}
			file >> std::ws;
			if (!file.eof()) return false;
		}
		table = candidate;
		return true;
	}

	Glyph get(int mode, std::size_t entity) const { return table.at(mode).at(entity); }
};
