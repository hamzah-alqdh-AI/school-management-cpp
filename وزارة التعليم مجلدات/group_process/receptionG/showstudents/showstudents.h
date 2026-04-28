#pragma once
#include "alltypesf/alltypes.h"
#include "receptionG/reception.h"
class showstudents : public reception
{
	int id0, clas0, month0;
public:
	showstudents(int id, int clas, int month);
	void disition(student& s, consolI& ci);
	void rec(teatcher& t, consolI& ci) override;
	void rec(student& s, consolI& ci) override;
};