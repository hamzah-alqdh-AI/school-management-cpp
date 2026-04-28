#include "recsalary.h"
#include "typesave.h"
#include "editorfile/editorfile.h"
#include "personf/teatcherf/teatcher.h"
#include "consol_input/cinsalary/cinsalary.h"
#include "consol_input/justprint.h"
recsalary::recsalary(int month)
{
	x.month = month;
}
void recsalary::rec(teatcher& t, consolI& ci)
{
	std::unique_ptr<justprint> jp = std::make_unique<justprint>();
	if (!t.retgetsal(x.month))
	{
		dr.justprintsal = t.retsalaryafterpresent(x.month);
		dr.id = t.retid();
		dr.name = t.retname();
		dr.justprint = "Salary is : ";
		de = ci.cinn(dr);
		if (de.pres == 'y')
		{
			t.addDegreeORsalary(x);
			jp->coutt("He got it");
			data_editor ded;
			ded.ef = editF::getsalary;
			ded.month = x.month;
			ded.id = t.retid();
			std::unique_ptr<editor> e = std::make_unique<editor>();
			e->edit(ded);
		}
		else
			jp->coutt("he didn't got it");
	}
	else
		jp->coutt("He got it before");
}
void recsalary::rec(student& s, consolI& ci)
{}
