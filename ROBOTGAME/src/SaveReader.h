#pragma once
#include <charconv>
#include <istream>
#include <string>
#include <stdexcept>
#include <string_view>

class SaveReader
{
	std::istream& input;
public:
	explicit SaveReader(std::istream& input) : input(input) {}

	void require(bool condition, std::string_view message) const
	{
		if (!condition) throw std::runtime_error(std::string(message));
	}

	template<class T>
	T value(T minimum, T maximum, std::string_view message) const
	{
		std::string token;
		require(static_cast<bool>(input >> token), message);
		T result{};
		const auto conversion = std::from_chars(token.data(), token.data() + token.size(), result);
		require(conversion.ec == std::errc{} && conversion.ptr == token.data() + token.size() &&
			result >= minimum && result <= maximum, message);
		return result;
	}

	std::istream& stream() const { return input; }
};
