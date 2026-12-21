#pragma once
#include "Inventory.h"
#include "Ability.h"
#include <memory>
#include <string>
#include <vector>

class MovementManager;
class Status;
enum class Faction { Player, Enemy };

class Robot
{
	friend class GameSave;
	std::string name;
	Faction faction;
	int health, maxHealth, attackPower, speed, visibility, energy, maxEnergy;
	int experience = 0;
	int experienceToNextRank;
	int rank = 1;
	int pendingUpgrades = 0;
	bool processingStatuses = false;
	std::vector<std::unique_ptr<Status>> statuses;
	std::vector<std::unique_ptr<Ability>> abilities;
	std::unique_ptr<Inventory> inventory;
	void increaseRank();
	void removeExpiredStatuses();

public:
	Robot(const std::string& name, Faction faction, int maxHealth, int attackPower,
		int speed, int visibility, int maxEnergy, int experienceToNextRank);
	~Robot();
	const std::string& getName() const;
	Faction getFaction() const;
	int getHealth() const;
	int getMaxHealth() const;
	int getAttackPower() const;
	int getSpeed() const;
	int getVisibility() const;
	int getEnergy() const;
	int getMaxEnergy() const;
	int getExperience() const;
	int getExperienceToNextRank() const;
	int getRank() const;
	int getPendingUpgrades() const;
	void takeDamage(int damage);
	void heal(int amount);
	bool changeMaxHealth(int value);
	bool changeAttackPower(int value);
	bool changeMaxEnergy(int value);
	bool changeSpeed(int value);
	bool changeVisibility(int value);
	bool consumeEnergy(int amount);
	void restoreEnergy(int amount);
	void restoreEnergyPerTurn();
	void gainExperience(int amount);
	void setEnemyRank(int value);
	void resetForNextLevel(bool keepStatuses = false);
	void interactWith(Robot& target);
	void addStatus(std::unique_ptr<Status> status);
	bool preventsMovement() const;
	bool preventsAbility();
	bool processStatusesAtTurnEnd();
	std::vector<std::string> getStatusDescriptions() const;
	bool addAbility(std::unique_ptr<Ability> ability);
	bool learnAbility(AbilityKind kind);
	bool upgradeAbility(int index);
	bool hasAbility(AbilityKind kind) const;
	int getAbilityCount() const;
	const Ability* getAbility(int index) const;
	bool useAbility(int index, MovementManager& movement, int x = 0, int y = 0);
	Inventory* getInventory();
	const Inventory* getInventory() const;
};
