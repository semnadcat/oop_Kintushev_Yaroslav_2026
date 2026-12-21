#include "SlowStatus.h"
#include "Robot.h"
#include "Components.h"
#include <algorithm>
#include <climits>
#include <utility>

SlowStatus::SlowStatus(int duration) : duration(std::max(1, duration)) {}
StatusKind SlowStatus::kind() const { return StatusKind::Slow; }
std::string SlowStatus::describe() const { return "Slow: " + std::to_string(duration); }
bool SlowStatus::isExpired() const { return duration <= 0; }
bool SlowStatus::merge(const Status& other)
{
	if (other.kind() != kind()) return false;
	const int added = static_cast<const SlowStatus&>(other).duration;
	duration += std::min(added, INT_MAX - duration);
	return true;
}
void SlowStatus::onTurnEnd(Robot&) { if (duration > 0) --duration; }
bool SlowStatus::preventsMovement() const { return duration > 0; }
