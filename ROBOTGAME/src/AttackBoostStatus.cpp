#include "AttackBoostStatus.h"
#include "Robot.h"
#include "Components.h"
#include <algorithm>
#include <climits>
#include <utility>

AttackBoostStatus::AttackBoostStatus(int bonus, int duration)
	: bonus(std::max(1, bonus)), duration(std::max(1, duration)) {}
StatusKind AttackBoostStatus::kind() const { return StatusKind::AttackBoost; }
std::string AttackBoostStatus::describe() const { return "Attack Boost: +" + std::to_string(bonus) + " (" + std::to_string(duration) + ")"; }
bool AttackBoostStatus::isExpired() const { return duration <= 0; }
void AttackBoostStatus::onTurnEnd(Robot&) { if (duration > 0) --duration; }
int AttackBoostStatus::attackBonus() const { return isExpired() ? 0 : bonus; }
