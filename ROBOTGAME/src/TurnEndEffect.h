#pragma once

class Robot;

class TurnEndEffect
{
public:
	virtual ~TurnEndEffect() = default;
	virtual void onTurnEnd(Robot& robot) = 0;
};
