#include "BurnStatus.h"
#include "Robot.h"
#include "Components.h"
#include <algorithm>
#include <climits>
#include <utility>

BurnStatus::BurnStatus(int duration, int damage, bool playerSource)
	: duration(std::max(1, duration)), damage(std::max(1, damage)), playerSource(playerSource) {}
StatusKind BurnStatus::kind() const { return StatusKind::Burn; }
std::string BurnStatus::describe() const { return "Burn: " + std::to_string(duration); }
bool BurnStatus::isExpired() const { return duration <= 0; }
bool BurnStatus::merge(const Status& other)
{
	if (other.kind() != kind()) return false;
	const auto& burn = static_cast<const BurnStatus&>(other);
	duration += std::min(burn.duration, INT_MAX - duration);
	playerSource = playerSource || burn.playerSource;
	return true;
}
void BurnStatus::onTurnEnd(Robot& robot)
{
	if (duration <= 0) return;
	--duration;
	robot.takeDamage(damage);
}
bool BurnStatus::creditsPlayer() const { return playerSource; }
