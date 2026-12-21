#pragma once

class AbilityBlocker
{
public:
	virtual ~AbilityBlocker() = default;
	virtual bool preventsAbility() = 0;
};
