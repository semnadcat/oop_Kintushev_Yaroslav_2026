#pragma once

class DamageSource
{
public:
	virtual ~DamageSource() = default;
	virtual bool creditsPlayer() const = 0;
};
