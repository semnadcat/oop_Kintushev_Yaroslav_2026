#pragma once
#include "Status.h"

class AttackBoostStatus : public Status,
	public TurnEndEffect,
	public AttackModifier
{
	friend class GameSave;
	int bonus;
	int duration;
public:
	AttackBoostStatus(int bonus, int duration);
	StatusKind kind() const override;
	std::string describe() const override;
	bool isExpired() const override;
	void onTurnEnd(Robot&) override;
	int attackBonus() const override;

	StatusEffects effects() override
	{
		StatusEffects result;
		result.turnEnd = this;
		result.attack = this;
		return result;
	}
};
