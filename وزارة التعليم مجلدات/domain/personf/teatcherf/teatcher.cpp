#include "teatcher.h"
#include "alltypesf/alltypes.h"
#include "Presentmonthf/Presentmonth.h"
#include "receptionG/reception.h"
#include <iostream>
using namespace std;
teatcher::teatcher(int i, string n, int a, int s) : person(i, n, a, 3), salary(s)
{
	forsal.resize(3);
	for (int i = 0; i < 3; i++)
	{
		forsal[i] = false;
	}
}
void teatcher::editor(string newth, editF kind) 
{
	person::editor(newth, kind);
	if (kind == editF::salary)
		salary = stoi(newth);
}
serper teatcher::retkind() const
{
	return serper::teatcher;
}
bool teatcher::retgetsal(int month) const
{
	return forsal[month - 1];
}
void teatcher::addDegreeORsalary(vardegandsal x) 
{
	if (x.month > 0 && x.month < 4)
	{
		if (!(forsal[x.month-1]))
			forsal[x.month-1] = true;
	}
}
float teatcher::retsalaryafterpresent(int month) const // ÏÇáÉ ÊÍÓÈ ÇáÑÇÊÈ ÈÚÏ ÎÕã ÇíÇã ÇáÛíÇÈ
{
	float s = float(salary);
	if (month > 0 && month < 4)
		return  s - ((s / 30) * pm[month - 1]->global());
}
int teatcher::retsalary() const
{
	return salary;
}
std::vector<bool> teatcher::retgetallsal() const
{
	return forsal;
}
void teatcher::accept(reception& rec, consolI& ci)
{
	rec.rec(*this, ci);
}