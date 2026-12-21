#pragma once
#include <string>
class Robot;

enum class ItemKind { Health, Energy, AttackBoost };

class Item
{
public:
	virtual ~Item() = 0;
	virtual ItemKind kind() const = 0;
	virtual std::string getName() const = 0;
	virtual bool use(Robot& robot) = 0;
};
inline Item::~Item() = default;
