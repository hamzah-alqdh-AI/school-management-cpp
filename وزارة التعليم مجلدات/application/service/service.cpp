#include "service.h"
#include "alltypesf/alltypes.h"
#include "fileRandC.h"
#include <iostream>
#include "typesave.h"
#include "tostorage/tostorage.h"
#include "storage.h"
#include "deletestorage/deletestorage.h"
#include "tostruct/tostruct.h"
#include "editorfile/editorfile.h"
#include "MIDf/MID.h" 
#include "sqlite\sqlite.h"
#include "sqlite\add_to_table\add_to_table.h"
#include "sqlite\data_bag_sql.h"
using std::make_unique;
using std::string;
using std::unique_ptr;
bool service::datatrue()
{
	if ((clas > 0 && salary > 0) || (name == "") || (age < 0))
		return false;
	return true;
}
bool service::edittrue(string newth, editF kind)
{
	if (kind == editF::name)
	{
		if (newth != "")
			return true;
	}
	if (kind == editF::age)
	{
		if (!(age < 0 || age>100))
			return true;
	}
	if (kind == editF::salary)
	{
		if (salary > 0)
			return true;
	}
	if (kind == editF::clas)
	{
		if (clas > 0 && clas <= 12)
			return true;
	}
	return false;
}
void service::editfile(data_editor de)
{
	unique_ptr<editor> edit = make_unique<editor>();
	edit->edit(de);
}
service::service()
{
	cont = make_unique<controller>();
}
void service::make_person(storage& s, string gname, int gage, int gsalary, int gclas)
{
	name = gname;
	age = gage;
	salary = gsalary;
	clas = gclas;
	if (!datatrue())
		return;
	fac = make_unique<factory>(cont->retroot(), name, age, salary, clas, depth, counter, cre, should); 
	unique_ptr<tostorage> ts = make_unique<tostorage>();
	int idd = fac->retpersonstorage()->retid();
	data_person dp = ts->change(*fac->retpersonstorage());
	s.save(dp);
	cont->insertperson(fac->retperson());
	std::cout << name << "||" << clas << "||" << idd << "\n";
}
serper service::retkind(int id)
{
	return cont->retkind(id);
}
void service::adddegorsal(int id, vardegandsal x)
{
	cont->adddegreeORsal(id, x);
	data_editor de;
	de.id = id;
	unique_ptr<add_to_table> att = make_unique<add_to_table>();
	if (x.clas == 0)
	{
		//de.ef = editF::getsalary; // filestorage
		//de.month = x.month;  // filestorage
		att->update_status_salary({ id, x.month, 1 });
	}
	else
	{
		//de.ef = editF::addgrade1; // filestorage
		//de.clas = x.clas; // filestorage
		//de.vd = x; // filestorage
		int subs;
		if (x.clas <= 6)
			subs = 3;
		else
			subs = 5;
		char k;
		if (x.kd == kindDegree::paper)
			k = 'p';
		else if (x.kd == kindDegree::homeW)
			k = 'h';
		else
			k = 'o';
		for (int i = 1; i <= subs; i++)
			att->update_grade({ id, i, x.month, k, x.degree[i - 1] });
	}
	editfile(de);
}
void service::delANDedi(req r, int id, string newthing, editF kind)
{
	unique_ptr<add_to_table> att = make_unique<add_to_table>();
	if (r == req::deletee)
	{
		delfile df;
		df.id = id;
		df.kp = cont->retkind(id);
		if(df.kp == serper::student)
		{
			df.clas = cont->searchbyref(id)->retclass();
			//std::cout<<"h/";
		}
		cont->deleteperson(id);
		unique_ptr<MTID> d = make_unique<MTID>();
		d->deleteID(cont->retroot(), id);
		//unique_ptr<deletestorage> ds = make_unique<deletestorage>();
		//ds->delet(df);
		//(df.kp == serper::student) ? att->delete_student(id) : att->delete_teacher(id);
		att->test();
	}
	else if (r == req::editor)
	{
		data_editor de;
		de.clas = cont->retclass(id);
		cont->editor(id, newthing, kind);
		//de.id = id;
		//de.ef = kind;
		//de.kp = cont->retkind(id);
		//de.newthing = newthing;
		//editfile(de);
		if (kind == editF::name)
			(cont->retkind(id) == serper::student) ? att->update_name_student(id, newthing) : att->update_name_teacher(id, newthing);
	}
}
int service::retclass(int id)
{
	return cont->retclass(id);
}
void service::addpresentday(int month, int day, int id)
{
	unique_ptr<add_to_table> att = make_unique<add_to_table>();
	cont->addpresentday(month, day, id);
	data_editor de;
	de.id = id;
	de.kp = cont->retkind(id);
	if (de.kp == serper::student)
		de.clas = cont->retclass(id);
	else
		de.salap = cont->searchbyref(id)->retsalaryafterpresent(month);
	de.ef = editF::presentday;
	de.month = month;
	de.day = day;
	//editfile(de);
	att->update_attendance({ id, month, day, 1 });
}
void service::presentall_S(int month, int day, int clas)
{
	unique_ptr<reception> rec;
	unique_ptr<consolI> ci;
	rec = make_unique<recpresentS>(month, day, clas);
	ci = make_unique<cinpresST>();
	cont->loopall(*rec, *ci);
}
void service::presentall_T(int month, int day)
{
	unique_ptr<reception> rec;
	unique_ptr<consolI> ci;
	rec = make_unique<recpresentT>(month, day);
	ci = make_unique<cinpresST>();
	cont->loopall(*rec, *ci);
}
void service::addgradeall(int month, int clas, kindDegree kd)
{
	unique_ptr<reception> rec;
	unique_ptr<consolI> ci;
	rec = make_unique<recGrade>(month, clas ,kd);
	ci = make_unique<CinputGrade>();
	cont->loopall(*rec, *ci);
}
void service::getsalaryall(int month)
{
	unique_ptr<reception> rec = make_unique<recsalary>(month);
	unique_ptr<consolI> ci = make_unique<cinsalary>();
	cont->loopall(*rec, *ci);
}
void service::printallS(int id, int clas, int month)
{
	unique_ptr<reception> rec;
	unique_ptr<consolI> ci;
	rec = make_unique<showstudents>(id, clas ,month);
	ci = make_unique<coutdataS>();
	cont->loopall(*rec, *ci);
}
void service::printallT(int id)
{
	unique_ptr<reception> rec;
	unique_ptr<consolI> ci;
	rec = make_unique<showteatcher>(id);
	ci = make_unique<coutteatcher>();
	cont->loopall(*rec, *ci);
}
void service::paidf(int id, int p)
{
	if (cont->retkind(id) == serper::student)
	{
		cont->searchbyref(id)->paidf(p);
		data_editor de;
		de.kp = cont->retkind(id);
		de.ef = editF::paid;
		de.id = id;
		de.clas = cont->searchbyref(id)->retclass();
		de.newthing = std::to_string(cont->searchbyref(id)->retpaid());
		editfile(de);
	}
}
void service::printpresS(int clas, int month)
{
	unique_ptr<reception> rec;
	unique_ptr<consolI> ci;
	rec = make_unique<presorabs>(clas, month);
	ci = make_unique<coutpresS>();
	cont->loopall(*rec, *ci);
}
void service::printpresT(int month)
{
	unique_ptr<reception> rec;
	unique_ptr<consolI> ci;
	rec = make_unique<presorabst>(month);
	ci = make_unique<coutpresT>();
	cont->loopall(*rec, *ci);
}
void service::loadall()
{
	//unique_ptr<tostruct> ts = make_unique<tostruct>();
	std::vector<std::unique_ptr<person>> p;
	//p = ts->change();
	unique_ptr<sqlite> sq = make_unique<sqlite>();
	p = sq->load();
	for (int i = 0; i < p.size(); i++)
	{
		int id = p[i]->retid();
		//std::string n = p[i]->retname();
		cont->insertperson(move(p[i]));
		unique_ptr<MTID> mt = make_unique<MTID>();
		mt->insertid(cont->retroot(), id);
		//std::cout << n << " : done\n";
	}
	//showtreeid();
	show();
}
void service::call()
{
	//std::unique_ptr<MTID> mt = std::make_unique<MTID>();
	/*int dep = 0;
	mt->show(cont->retroot().get(), 0);
	std::cout << "---------------------------------------\n";
	mt->reBalance(cont->retroot());
	dep = 0;*/
	//mt->show(cont->retroot().get(), 0);
}
void service::show()
{
	cont->show();
}
void service::showtreeid()
{
	unique_ptr<MTID> mt = make_unique<MTID>();
	mt->show(cont->retroot().get(), 0);
}