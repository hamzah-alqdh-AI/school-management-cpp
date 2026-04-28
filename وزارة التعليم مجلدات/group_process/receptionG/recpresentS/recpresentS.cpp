#include "recpresentS.h"
#include "typesave.h"
#include "editorfile/editorfile.h"
#include "personf/studentf/student.h"
#include "consol_input/cinpresST/cinpresST.h"
recpresentS::recpresentS(int m, int d, int clas):month(m),day(d)
{
	dr.clas = clas;
}
void recpresentS::rec(teatcher& t, consolI& ci)
{ }
void recpresentS::rec(student& s, consolI& ci)
{ 
	if (dr.clas == s.retclass())
	{
		dr.id = s.retid();
		dr.kindper = "Student";
		dr.name = s.retname();
		de = ci.cinn(dr);
		if (de.pres == 'y')
		{
			s.addpresentday(month, day);
			data_editor de;
			de.id = s.retid();
			de.kp = serper::student;
			de.clas = s.retclass();
			de.ef = editF::presentday;
			de.month = month;
			de.day = day;
			std::unique_ptr<editor> e = std::make_unique<editor>();
			e->edit(de);
		}
	}
}