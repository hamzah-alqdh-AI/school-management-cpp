#include "showteatcher.h"
#include "personf/teatcherf/teatcher.h"
#include "consol_input/coutteatcher/coutteatcher.h"
#include "consol_input/justprint.h"
showteatcher::showteatcher(int id)
{
	id0 = id;
}
void showteatcher::rec(teatcher& t, consolI& ci)
{
	if (id0 == 0 || id0 == t.retid())
	{
		dr.id = t.retid();
		dr.name = t.retname();
		dr.age = t.retage();
		dr.justprintsal = t.retsalary();
		dr.forsal = t.retgetallsal();
		dr.salAP.resize(dr.forsal.size());
		for (int i = 0; i < dr.salAP.size(); i++)
			dr.salAP[i] = t.retsalaryafterpresent(i + 1);
		de = ci.cinn(dr);
	}
}
void showteatcher::rec(student& s, consolI& ci)
{
}