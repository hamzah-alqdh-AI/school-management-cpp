#include "showstudents.h"
#include "personf/studentf/student.h"
#include "consol_input/coutdataS/coutdataS.h"
#include "consol_input/justprint.h"
showstudents::showstudents(int id, int clas, int month)
{
	id0 = id;
	clas0 = clas;
	month0 = month - 1;
	if (month0 <= 0)
	{
		month0++;
		if (month0 == 1)
			month0 = 100;
	}
}
void showstudents::rec(teatcher& t, consolI& ci)
{
}
void showstudents::disition(student& s, consolI& ci)
{
	if (month0 == 0)
	{
		dr.MNS.resize(s.retsizemonth());
		for (int i = 0; i < s.retsizemonth(); i++)
		{
			dr.MNS[i].msub = s.retsubm(i);
			dr.total = s.rettotal(i);
			dr.avrage = s.retavrage(i);
		}
	}
	else
	{
		if (dr.month == 100)
			dr.month = 0;
		dr.MNS.resize(1);
		dr.MNS[0].msub = s.retsubm(dr.month);
		dr.total = s.rettotal(dr.month);
		dr.avrage = s.retavrage(dr.month);
	}
	de = ci.cinn(dr);
}
void showstudents::rec(student& s, consolI& ci)
{
	dr.id = s.retid();
	dr.name = s.retname();
	dr.age = s.retage();
	dr.clas = s.retclass();
	dr.month = month0;
	dr.tuf = s.rettuf();
	dr.paid = s.retpaid();
	if (id0 != 0)
	{
		if (id0 == dr.id)
			showstudents::disition(s, ci);
		return;
	}
	if (clas0 == 0 || clas0 == s.retclass())
		showstudents::disition(s, ci);
}