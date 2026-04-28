#pragma once
#include "alltypesf/alltypes.h"
#include "receptionG/reception.h"
class presorabst : public reception
{
	int month0;
public:
	presorabst(int month);
	void rec(teatcher& t, consolI& ci) override;
	void rec(student& s, consolI& ci) override;
};