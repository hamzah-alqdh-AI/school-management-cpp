#include "person.h"
#include "alltypesf/alltypes.h"
#include "Presentmonthf/Presentmonth.h"
#include <iostream>
using namespace std;
person::person(int i, string n, int a, int cm) 
{
	id = i;
	name = n;
	age = a;
	pm.reserve(cm);
	for (int i = 0; i < cm; i++)
	{
		pm.push_back(make_unique<presentmonth>(30));
	}
}
int person::retid() const 
{
	return id;
}
string person::retname() const
{
	return name;
}
serper person::retkind() const
{
	return serper::nothing;
}
int person::retsizemonth() const
{
	return pm.size();
}
bool person::retgetsal(int month) const
{
	return false;
}
int person::retclass() const
{
	return 0;
}
int person::retsalary() const
{
	return 0;
}
int person::retage() const
{
	return age;
}
int person::rettuf() const
{
	return 0;
}
int person::retpaid() const
{
	return 0;
}
vector<nodesub> person::retsubm(int mon) const
{
	vector<nodesub> h;
	h.resize(1);
	return h;
}
void person::editor(std::string newth, editF kind)
{
	if (kind == editF::name)
		name = newth;
	else if (kind == editF::age)
		age = stoi(newth);
}
void person::addDegreeORsalary(vardegandsal x)
{
}
void person::paidf(int p)
{
}
void person::addpresentday(int month, int day) // œ«·… · Õ÷Ì— «·€Ì«» Ê«·Õ÷Ê— ﬂ· ÌÊ„
{
	if ((month > 0 && month < 4) && (day > 0 && day < 32))
		pm[month - 1]->oneday(day - 1);
}
float person::retsalaryafterpresent(int month) const // œ«·…  Õ”» «·—« » »⁄œ Œ’„ «Ì«„ «·€Ì«»
{
	return 0;
}
const vector<bool> person::getpresent(int month) const
{
	if (month > 0 && month < 4)
	{
		return pm[month - 1]->getpresent();
	}
	static const vector<bool> empty;
	return empty;
}
std::vector<bool> person::retgetallsal() const
{
	std::vector<bool> empty;
	return empty;
}