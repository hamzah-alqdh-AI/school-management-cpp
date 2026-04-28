#include "recpresentT.h"
#include "typesave.h"
#include "editorfile/editorfile.h"
#include "personf/teatcherf/teatcher.h"
#include "consol_input/cinpresST/cinpresST.h"
recpresentT::recpresentT(int m, int d) :month(m), day(d)
{
}
void recpresentT::rec(teatcher& t, consolI& ci)
{
	dr.id = t.retid();
	dr.kindper = "Teatcher";
	dr.name = t.retname();
	de = ci.cinn(dr);
	if (de.pres == 'y')
	{
		t.addpresentday(month, day);
		data_editor de;
		de.id = t.retid();
		de.kp = serper::teatcher;
		de.salap = t.retsalaryafterpresent(month);
		de.ef = editF::presentday;
		de.month = month;
		de.day = day;
		std::unique_ptr<editor> e = std::make_unique<editor>();
		e->edit(de);
	}
}
void recpresentT::rec(student& s, consolI& ci)
{
}