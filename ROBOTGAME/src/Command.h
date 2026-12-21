#pragma once
#include <array>
#include <string_view>

enum class Action
{
	North, South, West, East, Ability, Item, End, View, Learn, Upgrade, Save, Load, Menu
};

struct Command
{
	Action action;
	int index = 0;
	int x = 0;
	int y = 0;

	static constexpr std::array<std::string_view, 13> names{
		"north", "south", "west", "east", "ability", "item", "end",
		"view", "learn", "upgrade", "save", "load", "menu"
	};
	static constexpr std::string_view defaults = "wsadfievugklq";
};
