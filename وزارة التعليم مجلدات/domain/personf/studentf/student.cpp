#include "student.h"
#include "monthf/month.h"
#include "receptionG/reception.h"
using namespace std;
student::student(int i, string n, int a, int c) : person(i, n, a), clas(c)
{
	m.resize(3);
	for (auto& mon : m)
		mon = make_unique<month>(clas);
	if (clas <= 6)
		tuf = 1000;
	else
		tuf = 1500;
	paid = 0;
}
void student::editor(std::string newth, editF kind) 
{
	person::editor(newth, kind);
	if (kind == editF::clas)
		clas = std::stoi(newth);
}
serper student::retkind() const
{
	return serper::student;
}
void student::addDegreeORsalary(vardegandsal x) 
{
	if (x.month == 1)
		m[0]->maininsert(x.kd, x.degree);
	else if (x.month == 2)
		m[1]->maininsert(x.kd, x.degree);
	else if (x.month == 3)
		m[2]->maininsert(x.kd, x.degree);
}
void student::paidf(int p)
{
	if (p + paid > tuf)
		return;
	paid += p;
}
int student::retclass() const
{
	return clas;
}
int student::retsizemonth() const
{
	return m.size();
}
std::vector<nodesub> student::retsubm(int mon) const
{
	return m[mon]->returnallsub();
}
int student::rettotal(int mon) const
{
	return m[mon]->rettotal();
}
float student::retavrage(int mon) const
{
	return m[mon]->retavrage();
}
void student::accept(reception& rec, consolI& ci)
{
	rec.rec(*this, ci);
}
int student::rettuf() const
{
	return tuf;
}
int student::retpaid() const
{
	return paid;
}