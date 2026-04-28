#pragma once
#include "alltypesf/alltypes.h"
#include "receptionG/reception.h"
class recGrade : public reception
{
	vardegandsal x;
public:
	recGrade(int month, int clas, kindDegree kd);
	void rec(teatcher& t, consolI& ci) override;
	void rec(student& s, consolI& ci) override;
};