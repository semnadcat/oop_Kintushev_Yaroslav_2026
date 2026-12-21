#pragma once
#include "Command.h"
#include <array>
#include <filesystem>
#include <optional>
#include <string>

class CommandInput
{
	std::array<char, Command::names.size()> keys{};
	std::optional<std::string> arguments;
	bool fallback = false;

public:
	explicit CommandInput(const std::filesystem::path& path);
	bool usesFallback() const;
	std::string_view bindings() const;
	bool readAction(std::optional<Action>& action);
	bool readLine(std::string& line) const;
	bool readArguments(std::string& line);
};
