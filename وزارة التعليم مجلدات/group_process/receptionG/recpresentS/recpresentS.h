#pragma once
#include "alltypesf/alltypes.h"
#include "receptionG/reception.h"
class recpresentS : public reception
{
	int month, day;
public:
	recpresentS(int m, int d, int clas);
	void rec(teatcher& t, consolI& ci) override;
	void rec(student& s, consolI& ci) override;
};