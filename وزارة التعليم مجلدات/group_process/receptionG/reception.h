#pragma once
#include "alltypesf/alltypes.h"
class teatcher;
class student;
class consolI;
class reception
{
protected:
	datarec dr;
	dataEmer de;
public:
	virtual void rec(teatcher& t, consolI& ci) = 0;
	virtual void rec(student& s, consolI& ci) = 0;
	virtual ~reception() = default;
};