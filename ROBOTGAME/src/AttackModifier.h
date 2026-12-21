#pragma once

class AttackModifier
{
public:
	virtual ~AttackModifier() = default;
	virtual int attackBonus() const = 0;
};
