#pragma once
#include "alltypesf/alltypes.h"
#include "receptionG/reception.h"
class presorabs : public reception
{
	int clas0, month0;
public:
	presorabs(int clas, int month);
	void rec(teatcher& t, consolI& ci) override;
	void rec(student& s, consolI& ci) override;
};