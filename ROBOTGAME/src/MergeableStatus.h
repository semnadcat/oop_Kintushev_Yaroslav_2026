#pragma once

class Status;

class MergeableStatus
{
public:
	virtual ~MergeableStatus() = default;
	virtual bool merge(const Status& other) = 0;
};
