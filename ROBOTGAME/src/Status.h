#pragma once
#include "StatusKind.h"
#include "StatusEffects.h"
#include <string>

class Status
{
public:
	virtual ~Status() = 0;
	virtual StatusKind kind() const = 0;
	virtual std::string describe() const = 0;
	virtual StatusEffects effects() = 0;
	virtual bool isExpired() const = 0;
};
