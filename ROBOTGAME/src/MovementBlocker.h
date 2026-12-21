#pragma once

class MovementBlocker
{
public:
	virtual ~MovementBlocker() = default;
	virtual bool preventsMovement() const = 0;
};
