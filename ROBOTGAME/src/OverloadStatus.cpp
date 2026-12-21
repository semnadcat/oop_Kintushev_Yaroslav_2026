#include "OverloadStatus.h"
#include "Robot.h"
#include "Components.h"
#include <algorithm>
#include <climits>
#include <utility>


StatusKind OverloadStatus::kind() const { return StatusKind::Overload; }
std::string OverloadStatus::describe() const { return "Overload"; }
bool OverloadStatus::isExpired() const { return !active; }
bool OverloadStatus::merge(const Status& other) { return other.kind() == kind(); }
bool OverloadStatus::preventsAbility() { return std::exchange(active, false); }
