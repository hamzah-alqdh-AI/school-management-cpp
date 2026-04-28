#pragma once
#include "alltypesf/alltypes.h"
#include "receptionG/reception.h"
class showteatcher : public reception
{
	int id0;
public:
	showteatcher(int id);
	void disition(student& s, consolI& ci);
	void rec(teatcher& t, consolI& ci) override;
	void rec(student& s, consolI& ci) override;
};