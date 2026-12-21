#pragma once
#include "Status.h"
#include "Item.h"

class ItemPickupStatus : public Status,
	public TurnEndEffect
{
	friend class GameSave;
	ItemKind item;
	bool expired = false;
public:
	explicit ItemPickupStatus(ItemKind item);
	StatusKind kind() const override;
	std::string describe() const override;
	bool isExpired() const override;
	void onTurnEnd(Robot& robot) override;

	StatusEffects effects() override
	{
		StatusEffects result;
		result.turnEnd = this;
		return result;
	}
};
