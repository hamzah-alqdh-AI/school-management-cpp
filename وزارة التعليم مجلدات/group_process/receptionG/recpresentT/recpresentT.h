#pragma once
#include "alltypesf/alltypes.h"
#include "receptionG/reception.h"
class recpresentT : public reception
{
	int month, day;
public:
	recpresentT(int m, int d);
	void rec(teatcher& t, consolI& ci) override;
	void rec(student& s, consolI& ci) override;
};