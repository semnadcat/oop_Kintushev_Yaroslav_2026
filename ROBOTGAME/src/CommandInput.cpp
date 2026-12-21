#include "CommandInput.h"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <fstream>
#include <iostream>
#ifdef _WIN32
#include <conio.h>
#include <io.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

CommandInput::CommandInput(const std::filesystem::path& path)
{
	std::ifstream input(path);
	std::string name, key;
	std::array<char, Command::names.size()> candidate{};
	std::size_t count = 0;
	bool valid = true;
	while (input >> name)
	{
		if (!(input >> key) || key.size() != 1 ||
			!std::isalnum(static_cast<unsigned char>(key.front()))) { valid = false; break; }
		const auto found = std::find(Command::names.begin(), Command::names.end(), name);
		if (found == Command::names.end()) { valid = false; break; }
		const auto index = static_cast<std::size_t>(found - Command::names.begin());
		const char normalized = static_cast<char>(std::tolower(static_cast<unsigned char>(key.front())));
		if (candidate[index] || std::find(candidate.begin(), candidate.end(), normalized) != candidate.end()) { valid = false; break; }
		candidate[index] = normalized;
		++count;
	}
	fallback = !valid || count != keys.size() || !input.eof();
	if (fallback) std::copy(Command::defaults.begin(), Command::defaults.end(), keys.begin());
	else keys = candidate;
}

bool CommandInput::usesFallback() const { return fallback; }
std::string_view CommandInput::bindings() const { return {keys.data(), keys.size()}; }

bool CommandInput::readAction(std::optional<Action>& action)
{
	action.reset();
	arguments.reset();
	int pressed = -1;
#ifdef _WIN32
	if (_isatty(_fileno(stdin)))
	{
		pressed = _getch();
		if (pressed == 0 || pressed == 224)
		{
			_getch();
			return true;
		}
		if (pressed == 3 || pressed == 26) return false;
	}
#else
	termios previous{};
	if (isatty(STDIN_FILENO) && tcgetattr(STDIN_FILENO, &previous) == 0)
	{
		termios immediate = previous;
		immediate.c_lflag &= ~(ICANON | ECHO);
		immediate.c_cc[VMIN] = 1;
		immediate.c_cc[VTIME] = 0;
		if (tcsetattr(STDIN_FILENO, TCSANOW, &immediate) == 0)
		{
			pressed = std::cin.get();
			tcsetattr(STDIN_FILENO, TCSANOW, &previous);
			if (pressed == EOF || pressed == 4) return false;
		}
	}
#endif
	if (pressed == -1)
	{
		std::string line;
		if (!readLine(line)) return false;
		const auto start = line.find_first_not_of(" \t");
		if (start == std::string::npos) return true;
		pressed = static_cast<unsigned char>(line[start]);
		const auto argumentStart = line.find_first_not_of(" \t", start + 1);
		if (argumentStart != std::string::npos) arguments = line.substr(argumentStart);
	}
	const char normalized = static_cast<char>(std::tolower(static_cast<unsigned char>(pressed)));
	const auto match = std::find(keys.begin(), keys.end(), normalized);
	if (match != keys.end()) action = static_cast<Action>(match - keys.begin());
	return true;
}

bool CommandInput::readLine(std::string& line) const { return static_cast<bool>(std::getline(std::cin, line)); }

bool CommandInput::readArguments(std::string& line)
{
	if (!arguments) return readLine(line);
	line = std::move(*arguments);
	arguments.reset();
	return true;
}
