#pragma once
#include <algorithm>
#include <array>
#include <climits>
#include <random>
#include <stdexcept>

class Difficulty
{
	int grade = 0;
	int flags = 0;

public:
	enum Modifier { SingleCast = 1, RandomStatus = 2, KeepStatuses = 4, NoUpgrade = 8 };

	Difficulty() = default;
	Difficulty(int grade, int flags) : grade(grade), flags(flags)
	{
		int count = 0;
		for (int bit : {1, 2, 4, 8}) if (flags & bit) ++count;
		if (grade < 0 || grade > 3 || flags < 0 || flags > 15 || count != (grade == 3 ? 4 : grade))
			throw std::invalid_argument("Invalid difficulty modifiers");
	}

	static Difficulty draw(int grade, std::mt19937& random)
	{
		if (grade < 0 || grade > 3) throw std::invalid_argument("Invalid difficulty");
		if (grade == 0 || grade == 3) return Difficulty(grade, grade == 0 ? 0 : 15);
		std::array<int, 4> bits{SingleCast, RandomStatus, KeepStatuses, NoUpgrade};
		std::shuffle(bits.begin(), bits.end(), random);
		return Difficulty(grade, grade == 1 ? bits[0] : bits[0] | bits[1]);
	}

	int level() const { return grade; }
	int mask() const { return flags; }
	bool has(Modifier flag) const { return (flags & flag) != 0; }
	int enemyRank(int base) const { return base + std::min(grade, INT_MAX - base); }
};
