#pragma once
#include "Status.h"

class OverloadStatus : public Status,
	public MergeableStatus,
	public AbilityBlocker
{
	friend class GameSave;
	bool active = true;
public:
	StatusKind kind() const override;
	std::string describe() const override;
	bool isExpired() const override;
	bool merge(const Status& other) override;
	bool preventsAbility() override;

	StatusEffects effects() override
	{
		StatusEffects result;
		result.merging = this;
		result.ability = this;
		return result;
	}
};
