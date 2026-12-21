#pragma once
#include "Status.h"

class BurnStatus : public Status,
	public MergeableStatus,
	public TurnEndEffect,
	public DamageSource
{
	friend class GameSave;
	int duration;
	int damage;
	bool playerSource;
public:
	BurnStatus(int duration, int damage, bool playerSource = false);
	StatusKind kind() const override;
	std::string describe() const override;
	bool isExpired() const override;
	bool merge(const Status& other) override;
	void onTurnEnd(Robot& robot) override;
	bool creditsPlayer() const override;

	StatusEffects effects() override
	{
		StatusEffects result;
		result.merging = this;
		result.turnEnd = this;
		result.source = this;
		return result;
	}
};
