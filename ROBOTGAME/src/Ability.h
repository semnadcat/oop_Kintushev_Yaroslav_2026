#pragma once
#include <string>

class Robot;
class MovementManager;

enum class AbilityKind { Area, Ranged, Heal, Teleport };

class Ability
{
public:
	virtual ~Ability() = 0;
	virtual AbilityKind kind() const = 0;
	virtual std::string getName() const = 0;
	virtual bool needsTarget() const = 0;
	virtual bool use(Robot& robot, MovementManager& movement, int x, int y) = 0;
	virtual bool upgrade() = 0;
};
inline Ability::~Ability() = default;
