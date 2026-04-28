#include "request_data.h"
#include "alltypesf/alltypes.h"
#include "fileC.h"
#include <iostream>
#include "storage.h"
#include "filestorage/filestorage.h"
#include "sqlite\sqlite.h"
#include "report.h"
#include <fstream>
#include <filesystem>
#include "backdoor/cleanline.h"
#include <string>
#include <conio.h>
kindDegree request_data::change(int k)
{
	if (k == 1)
		return kindDegree::paper;
	else if (k == 2)
		return kindDegree::homeW;
	else if (k == 3)
		return kindDegree::oral;
}
void request_data::test(service& serr, storage& s, int ii, int jj)
{
	std::cout << "ADD student press : ";
	char ch = _getch();
	//serr.showtreeid();
	for (int i = 1; i < ii; i++)
	{
		for (int j = 0; j < jj; j += 1)
		{
			//std::cout << i << " : " << j << '\n';
			serr.make_person(s, std::to_string(j), 19, i, 0);
		}
	}
	//serr.showtreeid();
	//ser->show();
	std::cout << "delete : ";
	ch = _getch();
	std::ifstream in("data/IDS.txt");
	std::ofstream out("data/temp.txt");
	if (!in)
	{
		std::cout << "IDS dont open\n";
		return;
	}
	std::string line = "";
	int o = 0;
	while (std::getline(in, line))
	{
		out << line << '\n';
		o++;
	}
	in.close();
	out.close();
	std::ifstream inn("data/temp.txt");
	if (!inn)
	{
		std::cout << "temp dont open\n";
		return;
	}
	cleanline cl;
	int id = 0;
	int oo = 0;
	while (std::getline(inn, line))
	{
		if (oo > o / 2)
			//break;
		line = cl.clean(line);
		//std::cout << line << '\n';
		line.erase(0, 2);
		id = std::stoi(line);
		if (oo % 2 == 0)
			serr.delANDedi(req::deletee, id, "", editF::age);
		oo++;
		//serr.show();
	}
	inn.close();
	std::filesystem::remove("data/temp.txt");
	//serr.showtreeid();
	//serr.show();
}
void request_data::disition()
{

	std::unique_ptr<storage> s = std::make_unique<sqlite>();
	ser = std::make_unique<service>();
	//ser->loadall();
	std::unique_ptr<report> re = std::make_unique<report>();
	for (int i = 1; i <= 12; i++)
	{
		ser->make_person(*s, std::to_string(i), 19, i, 0);
		for (int j = 0; j < 2; j++)
			ser->make_person(*s, std::to_string(i), 15, 0, i);
	}
	//re->makerep();
	//ser->call();
	//for (int i = 1; i <= 1; i++)
	//while(true)
	//{
	//	test(*ser, *s, 13, 2);
	//	std::cout << "--------------------------\n";
	//	ser->show();
	//	std::cout << "--------------------------\n";
	//}
	ser->delANDedi(req::deletee, 212049, "hamzah ali alqdh", editF::name);
	while(true)
	{
		std::unique_ptr<consoli0> ci0 = std::make_unique<addintintion>();
		db.ri = ci0->mainI(dbr).ri;
		if (db.ri == request_intention::add_teatcher)
		{
			ci0 = std::make_unique<addteatcher>();
			db = ci0->mainI(dbr);
			ser->make_person(*s, db.name, db.age, db.salary, db.clas);
		}
		else if (db.ri == request_intention::add_student)
		{
			ci0 = std::make_unique<addstudent>();
			db = ci0->mainI(dbr);
			ser->make_person(*s, db.name, db.age, db.salary, db.clas);
		}
		else if (db.ri == request_intention::delete_person)
		{
			ci0 = std::make_unique<deleteperson>();
			db = ci0->mainI(dbr);
			ser->delANDedi(req::deletee, db.id, "", editF::age);
		}
		else if (db.ri == request_intention::add_grade_one)
		{
			ci0 = std::make_unique<inputID>();
			db.id = ci0->mainI(dbr).id;
			if (ser->retkind(db.id) == serper::student)
			{
				int id = db.id;
				if (ser->retclass(db.id) <= 6)
					dbr.grade.resize(3);
				else
					dbr.grade.resize(5);
				ci0 = std::make_unique<addgradeone>();
				db = ci0->mainI(dbr);
				vardegandsal vd;
				vd.kd = change(db.kindgrade);
				vd.degree = db.grade;
				vd.clas = ser->retclass(id);
				vd.month = db.month;
				ser->adddegorsal(id, vd);
			}
		}
		else if (db.ri == request_intention::add_grade_all)
		{
			ci0 = std::make_unique<addgradeall>();
			db = ci0->mainI(dbr);
			ser->addgradeall(db.month, db.clas, change(db.kindgrade));
		}
		else if (db.ri == request_intention::getsalary_one)
		{
			ci0 = std::make_unique<inputID>();
			db.id = ci0->mainI(dbr).id;
			if (ser->retkind(db.id) == serper::teatcher)
			{
				ci0 = std::make_unique<getsalaryone>();
				vardegandsal vd;
				vd.month = ci0->mainI(dbr).month;
				ser->adddegorsal(db.id, vd);
			}
		}
		else if (db.ri == request_intention::get_salary_all)
		{
			ci0 = std::make_unique<getsalaryone>();
			db = ci0->mainI(dbr);
			ser->getsalaryall(db.month);
		}
		else if (db.ri == request_intention::editor)
		{
			ci0 = std::make_unique<editor>();
			db = ci0->mainI(dbr);
			if (ser->retkind(db.id) != serper::nothing)
				ser->delANDedi(req::deletee, db.id, db.newthing, db.ef);
		}
		else if (db.ri == request_intention::present_one)
		{
			ci0 = std::make_unique<present>();
			db = ci0->mainI(dbr);
			if(ser->retkind(db.id) != serper::nothing)
			{
				ci0 = std::make_unique<present>();
				if (db.present)
					ser->addpresentday(db.month, db.day, db.id);
			}
		}
		else if (db.ri == request_intention::present_student)
		{
			ci0 = std::make_unique<presentS>();
			db = ci0->mainI(dbr);
			ser->presentall_S(db.month, db.day, db.clas);
		}
		else if (db.ri == request_intention::present_teatcher)
		{
			ci0 = std::make_unique<presentT>();
			db = ci0->mainI(dbr);
			ser->presentall_T(db.month, db.day);
		}
		else if (db.ri == request_intention::print_S_all)
		{
			ci0 = std::make_unique<printallS>();
			db = ci0->mainI(dbr);
			ser->printallS(db.id, db.clas, db.month);
		}
		else if (db.ri == request_intention::pay_tuf)
		{
			ci0 = std::make_unique<paytuf>();
			db = ci0->mainI(dbr);
			if(ser->retkind(db.id) == serper::student)
				ser->paidf(db.id, db.tuf);
		}
		else if (db.ri == request_intention::print_t)
		{
			ci0 = std::make_unique<printallT>();
			db = ci0->mainI(dbr);
			ser->printallT(db.id);
		}
		else if (db.ri == request_intention::print_pres_S)
		{
			ci0 = std::make_unique<printpresS>();
			db = ci0->mainI(dbr);
			ser->printpresS(db.clas, db.month);
		}
		else if (db.ri == request_intention::print_pres_T)
		{
			ci0 = std::make_unique<printpresT>();
			db = ci0->mainI(dbr);
			ser->printpresT(db.month);
		}
	}
}