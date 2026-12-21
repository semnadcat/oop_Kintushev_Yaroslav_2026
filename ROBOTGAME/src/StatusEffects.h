#pragma once
#include "MergeableStatus.h"
#include "TurnEndEffect.h"
#include "MovementBlocker.h"
#include "AbilityBlocker.h"
#include "DamageAbsorber.h"
#include "AttackModifier.h"
#include "DamageSource.h"

// Non-owning views into the status. Use only while the status is alive.
struct StatusEffects
{
	MergeableStatus* merging = nullptr;
	TurnEndEffect* turnEnd = nullptr;
	MovementBlocker* movement = nullptr;
	AbilityBlocker* ability = nullptr;
	DamageAbsorber* shield = nullptr;
	AttackModifier* attack = nullptr;
	DamageSource* source = nullptr;
};
