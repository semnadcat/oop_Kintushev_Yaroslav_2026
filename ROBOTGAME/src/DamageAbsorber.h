#pragma once

class DamageAbsorber
{
public:
	virtual ~DamageAbsorber() = default;
	virtual int absorbDamage(int damage) = 0;
};
