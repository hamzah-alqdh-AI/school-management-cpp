#pragma once
#include "alltypesf/alltypes.h"
struct forpresmonth
{
	std::vector<bool> forpresday;
};
struct data_person
{
	serper kp;
	int id, age, clas, tuf, paid, salary;
	std::string name;
	std::vector<monthNsub> ms;
	std::vector<forpresmonth> forpres;
	std::vector<double> salap;
	std::vector<bool> forsal;
};
struct grades
{
	std::vector<int> p, h, sh;
};
struct delfile
{
	serper kp;
	int id;
	int clas = 0;
};
struct data_editor
{
	serper kp;
	editF ef;
	int clas = 0;
	int id;
	int month = 0;
	int day = 0;
	float salap = 0;
	vardegandsal vd;
	std::string newthing = "";
};