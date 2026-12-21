#include "ShieldStatus.h"
#include "Robot.h"
#include "Components.h"
#include <algorithm>
#include <climits>
#include <utility>

ShieldStatus::ShieldStatus(int strength) : strength(std::max(1, strength)) {}
StatusKind ShieldStatus::kind() const { return StatusKind::Shield; }
std::string ShieldStatus::describe() const { return "Shield: " + std::to_string(strength); }
bool ShieldStatus::isExpired() const { return strength <= 0; }
bool ShieldStatus::merge(const Status& other)
{
	if (other.kind() != kind()) return false;
	const int added = static_cast<const ShieldStatus&>(other).strength;
	strength += std::min(added, INT_MAX - strength);
	return true;
}
int ShieldStatus::absorbDamage(int damage)
{
	const int absorbed = std::min(damage, strength);
	strength -= absorbed;
	return damage - absorbed;
}
