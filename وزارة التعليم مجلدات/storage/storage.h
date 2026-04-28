#pragma once
#include "typesave.h"
class storage
{
public:
	virtual void save(const data_person& dp) = 0;
	virtual ~storage() = default;
};