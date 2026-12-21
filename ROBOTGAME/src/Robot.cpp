#include "Robot.h"
#include "MovementManager.h"
#include "Constants.h"
#include "Components.h"
#include <algorithm>
#include <climits>
#include <stdexcept>
#include <utility>

Robot::Robot(const std::string& name, Faction faction, int maxHealth, int attackPower,
	int speed, int visibility, int maxEnergy, int experienceToNextRank)
	: name(name), faction(faction), health(maxHealth), maxHealth(maxHealth),
	  attackPower(attackPower), speed(speed), visibility(visibility),
	  energy(maxEnergy), maxEnergy(maxEnergy), experienceToNextRank(experienceToNextRank),
	  inventory(faction == Faction::Player ? std::make_unique<Inventory>() : nullptr)
{
	if (name.empty() || maxHealth <= 0 || attackPower <= 0 || speed <= 0 ||
		visibility <= 0 || maxEnergy <= 0 || experienceToNextRank <= 0)
		throw std::invalid_argument("Invalid robot parameters");
}

Robot::~Robot() = default;
const std::string& Robot::getName() const { return name; }
Faction Robot::getFaction() const { return faction; }
int Robot::getHealth() const { return health; }
int Robot::getMaxHealth() const { return maxHealth; }
int Robot::getSpeed() const { return speed; }
int Robot::getVisibility() const { return visibility; }
int Robot::getEnergy() const { return energy; }
int Robot::getMaxEnergy() const { return maxEnergy; }
int Robot::getExperience() const { return experience; }
int Robot::getExperienceToNextRank() const { return experienceToNextRank; }
int Robot::getRank() const { return rank; }
int Robot::getPendingUpgrades() const { return pendingUpgrades; }

int Robot::getAttackPower() const
{
	int total = attackPower;
	for (const auto& status : statuses)
		if (const auto* modifier = status->effects().attack)
			total += std::min(modifier->attackBonus(), INT_MAX - total);
	return total;
}

void Robot::takeDamage(int damage)
{
	if (damage <= 0) return;
	for (auto& status : statuses)
	{
		auto* shield = status->effects().shield;
		if (!shield) continue;
		damage = shield->absorbDamage(damage);
		if (damage == 0) break;
	}
	health -= std::min(health, damage);
	if (!processingStatuses) removeExpiredStatuses();
}

void Robot::heal(int amount)
{
	if (amount > 0 && health > 0) health += std::min(amount, maxHealth - health);
}

bool Robot::changeMaxHealth(int value)
{
	if (value <= 0) return false;
	maxHealth = value;
	health = std::min(health, value);
	return true;
}

bool Robot::changeAttackPower(int value)
{
	if (value <= 0) return false;
	attackPower = value;
	return true;
}

bool Robot::changeSpeed(int value)
{
	if (value <= 0) return false;
	speed = value;
	return true;
}

bool Robot::changeVisibility(int value)
{
	if (value <= 0) return false;
	visibility = value;
	return true;
}

bool Robot::changeMaxEnergy(int value)
{
	if (value <= 0) return false;
	maxEnergy = value;
	energy = std::min(energy, value);
	return true;
}

bool Robot::consumeEnergy(int amount)
{
	if (amount <= 0 || amount > energy) return false;
	energy -= amount;
	return true;
}

void Robot::restoreEnergy(int amount)
{
	if (amount > 0) energy += std::min(amount, maxEnergy - energy);
}

void Robot::restoreEnergyPerTurn()
{
	restoreEnergy(GameConstants::Progression::ENERGY_RESTORED_PER_TURN);
}

void Robot::gainExperience(int amount)
{
	if (amount <= 0 || health <= 0) return;
	long long total = static_cast<long long>(experience) + amount;
	while (total >= experienceToNextRank)
	{
		total -= experienceToNextRank;
		increaseRank();
	}
	experience = static_cast<int>(total);
}

void Robot::increaseRank()
{
	using namespace GameConstants::Progression;
	if (rank < INT_MAX) ++rank;
	maxHealth += std::min(HEALTH_PER_RANK, INT_MAX - maxHealth);
	attackPower += std::min(ATTACK_PER_RANK, INT_MAX - attackPower);
	maxEnergy += std::min(ENERGY_PER_RANK, INT_MAX - maxEnergy);
	experienceToNextRank += std::min(EXPERIENCE_REQUIREMENT_INCREASE, INT_MAX - experienceToNextRank);
	heal(HEALTH_PER_RANK);
	restoreEnergy(ENERGY_PER_RANK);
	if (faction == Faction::Player && pendingUpgrades < rank - 1) ++pendingUpgrades;
}

void Robot::setEnemyRank(int value)
{
	if (faction != Faction::Enemy || value <= rank) return;
	using namespace GameConstants::Progression;
	const long long growth = static_cast<long long>(value) - rank;
	maxHealth += static_cast<int>(std::min(growth * HEALTH_PER_RANK, 0LL + INT_MAX - maxHealth));
	attackPower += static_cast<int>(std::min(growth * ATTACK_PER_RANK, 0LL + INT_MAX - attackPower));
	maxEnergy += static_cast<int>(std::min(growth * ENERGY_PER_RANK, 0LL + INT_MAX - maxEnergy));
	experienceToNextRank += static_cast<int>(std::min(growth * EXPERIENCE_REQUIREMENT_INCREASE, 0LL + INT_MAX - experienceToNextRank));
	rank = value;
	health = maxHealth;
	energy = maxEnergy;
}

void Robot::resetForNextLevel(bool keepStatuses)
{
	energy = maxEnergy;
	if (!keepStatuses) statuses.clear();
}

void Robot::interactWith(Robot& target)
{
	if (this == &target || health == 0 || target.health == 0) return;
	if (faction == target.faction) target.heal(GameConstants::Combat::ALLY_HEAL_AMOUNT);
	else target.takeDamage(getAttackPower());
}

void Robot::removeExpiredStatuses()
{
	statuses.erase(std::remove_if(statuses.begin(), statuses.end(),
		[](const auto& status) { return status->isExpired(); }), statuses.end());
}

void Robot::addStatus(std::unique_ptr<Status> status)
{
	if (!status || status->isExpired()) return;
	for (auto& current : statuses)
	{
		if (current->kind() != status->kind()) continue;
		auto* merging = current->effects().merging;
		if (merging && merging->merge(*status)) return;
	}
	statuses.push_back(std::move(status));
}

bool Robot::preventsMovement() const
{
	for (const auto& status : statuses)
		if (const auto* blocker = status->effects().movement)
			if (blocker->preventsMovement()) return true;
	return false;
}

bool Robot::preventsAbility()
{
	bool blocked = false;
	for (auto& status : statuses)
		if (auto* blocker = status->effects().ability)
			blocked = blocker->preventsAbility() || blocked;
	removeExpiredStatuses();
	return blocked;
}

bool Robot::processStatusesAtTurnEnd()
{
	bool playerKill = false;
	processingStatuses = true;
	for (auto& status : statuses)
	{
		if (health <= 0) break;
		const auto effects = status->effects();
		if (!effects.turnEnd) continue;
		effects.turnEnd->onTurnEnd(*this);
		if (health == 0 && effects.source)
			playerKill = effects.source->creditsPlayer();
	}
	processingStatuses = false;
	removeExpiredStatuses();
	return playerKill;
}

std::vector<std::string> Robot::getStatusDescriptions() const
{
	std::vector<std::string> descriptions;
	for (const auto& status : statuses)
		if (!status->isExpired()) descriptions.push_back(status->describe());
	return descriptions;
}

bool Robot::hasAbility(AbilityKind kind) const
{
	return std::any_of(abilities.begin(), abilities.end(),
		[kind](const auto& ability) { return ability->kind() == kind; });
}

bool Robot::addAbility(std::unique_ptr<Ability> ability)
{
	if (!ability || hasAbility(ability->kind()) ||
		abilities.size() >= GameConstants::Ability::MAX_ABILITY_COUNT) return false;
	abilities.push_back(std::move(ability));
	return true;
}

bool Robot::learnAbility(AbilityKind kind)
{
	if (pendingUpgrades == 0 || !addAbility(Components().ability(kind))) return false;
	--pendingUpgrades;
	return true;
}

bool Robot::upgradeAbility(int index)
{
	if (pendingUpgrades == 0 || !getAbility(index) || !abilities[index]->upgrade()) return false;
	--pendingUpgrades;
	return true;
}

int Robot::getAbilityCount() const { return static_cast<int>(abilities.size()); }
const Ability* Robot::getAbility(int index) const
{
	return index >= 0 && index < getAbilityCount() ? abilities[index].get() : nullptr;
}

bool Robot::useAbility(int index, MovementManager& movement, int x, int y)
{
	if (health <= 0 || !getAbility(index)) return false;
	const bool blocked = preventsAbility();
	const bool success = !blocked && abilities[index]->use(*this, movement, x, y);
	movement.recordAbility(*this, *abilities[index], x, y, success, blocked);
	return success;
}

Inventory* Robot::getInventory() { return inventory.get(); }
const Inventory* Robot::getInventory() const { return inventory.get(); }
