#include "presentmonth.h"
#include <memory>
#include <iostream>
using namespace std;
presentmonth::presentmonth(int m) : days(m), ispresent(days)
{
	ispresent.resize(days);
	for (int i = 0; i < days; i++)
	{
		ispresent[i] = false;
	}
}
void presentmonth::oneday(int i)
{
	if (i >=0 && i < days)
		ispresent[i] = true;
}
int presentmonth::global()
{
	int in = 0;
	for (int i = 0; i < days; i++)
	{
		if (!(ispresent[i]))
			in++;
	}
	return in;
}
vector<bool> presentmonth::getpresent() const
{
	return ispresent;
}