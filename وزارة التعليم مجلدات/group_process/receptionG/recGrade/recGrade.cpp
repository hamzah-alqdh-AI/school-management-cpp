#include "recGrade.h"
#include "typesave.h"
#include "editorfile/editorfile.h"
#include "personf/studentf/student.h"
#include "consol_input/CinputGrade/CinputGrade.h"
recGrade::recGrade(int month, int clas, kindDegree kd)
{
	x.clas = clas;
	x.month = month;
	x.kd = kd;
}
void recGrade::rec(teatcher& t, consolI& ci) {}
void recGrade::rec(student& s, consolI& ci)
{
	if (s.retclass() == x.clas)
	{
		if (x.clas <= 6)
			dr.degree.resize(3);
		else
			dr.degree.resize(5);
		dr.id = s.retid();
		de = ci.cinn(dr);
		x.degree = de.degree;
		s.addDegreeORsalary(x);
		data_editor de;
		de.id = s.retid();
		de.ef = editF::addgrade1;
		de.clas = s.retclass();
		de.vd = x;
		std::unique_ptr<editor> e = std::make_unique<editor>();
		e->edit(de);
	}
}