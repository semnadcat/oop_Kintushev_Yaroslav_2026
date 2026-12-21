#pragma once
#include "Status.h"
#include "Constants.h"

class SlowStatus : public Status,
	public MergeableStatus,
	public TurnEndEffect,
	public MovementBlocker
{
	friend class GameSave;
	int duration;
public:
	explicit SlowStatus(int duration = GameConstants::Status::SLOW_DURATION);
	StatusKind kind() const override;
	std::string describe() const override;
	bool isExpired() const override;
	bool merge(const Status& other) override;
	void onTurnEnd(Robot&) override;
	bool preventsMovement() const override;

	StatusEffects effects() override
	{
		StatusEffects result;
		result.merging = this;
		result.turnEnd = this;
		result.movement = this;
		return result;
	}
};
