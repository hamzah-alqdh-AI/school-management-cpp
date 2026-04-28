#pragma once
#include "alltypesf/alltypes.h"
#include "receptionG/reception.h"
class recsalary : public reception
{
	vardegandsal x;
public:
	recsalary(int month);
	void rec(teatcher& t, consolI& ci) override;
	void rec(student& s, consolI& ci) override;
};