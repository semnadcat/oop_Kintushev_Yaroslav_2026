#pragma once
#include "Status.h"

class ShieldStatus : public Status,
	public MergeableStatus,
	public DamageAbsorber
{
	friend class GameSave;
	int strength;
public:
	explicit ShieldStatus(int strength);
	StatusKind kind() const override;
	std::string describe() const override;
	bool isExpired() const override;
	bool merge(const Status& other) override;
	int absorbDamage(int damage) override;

	StatusEffects effects() override
	{
		StatusEffects result;
		result.merging = this;
		result.shield = this;
		return result;
	}
};
