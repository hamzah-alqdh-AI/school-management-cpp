#include "sqlite.h"
#include "sqlite3\sqlite3.h"
#include "tables\tables.h"
#include "add_to_table\add_to_table.h"
#include <vector>
#include "sqlite\data_bag_sql.h"
#include <iostream>
#include "personf\person.h"
#include "personf\studentf\student.h"
#include "personf\teatcherf\teatcher.h"
#include "alltypesf\global.h"
sqlite::sqlite()
{
	if (sqlite3_open("data/school.db", &db) != SQLITE_OK)
		return;
	sqlite3_exec(db, "PRAGMA foreign_keys = ON", nullptr, nullptr, nullptr);
	add = std::make_unique<add_to_table>();
	std::unique_ptr<tables> t = std::make_unique<tables>();
	t->make_tables(db);
}
sqlite::~sqlite()
{
	sqlite3_close(db);
}
void sqlite::main_save_student(const data_person& dp)
{
	data_bag_student dbs;
	dbs.id = dp.id;
	dbs.name = dp.name;
	dbs.age = dp.age;
	dbs.level = dp.clas;
	dbs.tuition = dp.tuf;
	dbs.paid = dp.paid;
	add->add_student(dbs);
}
void sqlite::save_grade(const data_person& dp)
{
	data_bag_grade dbg;
	dbg.student_id = dp.id;
	for (int i = 0; i < dp.ms.size(); i++)
	{
		dbg.month = i + 1;
		for (int j = 0; j < dp.ms[i].msub.size(); j++)
		{
			dbg.subject_id = j + 1;
			dbg.kind_grade = 'p';
			dbg.grade_value = dp.ms[i].msub[j].valueP;
			add->add_grade(dbg);
			dbg.kind_grade = 'h';
			dbg.grade_value = dp.ms[i].msub[j].valueH;
			add->add_grade(dbg);
			dbg.kind_grade = 'o';
			dbg.grade_value = dp.ms[i].msub[j].valueSH;
			add->add_grade(dbg);
		}
	}
}
void sqlite::save_attendance(const data_person& dp)
{
	data_bag_attendance dba;
	dba.person_id = dp.id;
	for (int i = 0; i < dp.forpres.size(); i++)
	{
		dba.month = i + 1;
		for (int j = 0; j < dp.forpres[i].forpresday.size(); j++)
		{
			dba.day = j + 1;
			dba.status = dp.forpres[i].forpresday[j];
			add->record_attendance(dba);
		}
	}
}
void sqlite::save_student(const data_person& dp)
{
	main_save_student(dp);
	save_grade(dp);
	save_attendance(dp);
}
void sqlite::main_save_teacher(const data_person& dp)
{
	data_bag_teacher dbt;
	dbt.id = dp.id;
	dbt.name = dp.name;
	dbt.age = dp.age;
	dbt.salary = dp.salary;
	add->add_teacher(dbt);	
}
void sqlite::save_salary(const data_person& dp)
{
	for (int i = 0; i < dp.forsal.size(); i++)
		add->add_salary_record(dp.id, i + 1, dp.forsal[i]);
}
void sqlite::save_teacher(const data_person& dp)
{
	main_save_teacher(dp);
	save_salary(dp);
	save_attendance(dp);
}
void sqlite::save(const data_person& dp)
{
	if(db)
	{
		if (dp.kp == serper::teatcher)
			save_teacher(dp);
		else
			save_student(dp);
	}
}
std::vector<forpresmonth> sqlite::get_attendance(int person_id)
{
	std::vector<forpresmonth> forpres(config::months);
	for (int i = 0; i < config::months; i++)
		forpres[i].forpresday.resize(30);
	std::string sql = R"(
							SELECT  month, day, status FROM attendance
							WHERE person_id = 
						)";
	sql += std::to_string(person_id) + ';';
	sqlite3_stmt* stmt;
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	while (sqlite3_step(stmt) == SQLITE_ROW)
	{
		int month = sqlite3_column_int(stmt, 0) - 1;
		forpres[month].forpresday.resize(30);
		int day = sqlite3_column_int(stmt, 1) - 1;
		bool status = bool(sqlite3_column_int(stmt, 2));
		forpres[month].forpresday[day] = status;
	}
	sqlite3_finalize(stmt);
	return forpres;
}
std::vector<monthNsub> sqlite::get_grades(int student_id)
{
	std::vector<monthNsub> ms(config::months);
	for (int i = 0; i < config::months; i++)
		ms[i].msub.resize(3);
	std::string sqlgrade = R"(
									SELECT subject_id, month, kind_grade, grade_value FROM grade_table
									WHERE student_id = 
							 )";
	sqlgrade += std::to_string(student_id) + ';';
	sqlite3_stmt* stmtg;
	//sqlite3_prepare_v2(db, sqlgrade.c_str(), -1, &stmtg, nullptr);
	int r = sqlite3_prepare_v2(db, sqlgrade.c_str(), -1, &stmtg, nullptr);
	/*if (r != SQLITE_OK)
		std::cout << "prepare error: " << sqlite3_errmsg(db) << "\n";*/
	//std::cout << "out : ";
	while (sqlite3_step(stmtg) == SQLITE_ROW)
	{
		//std::cout << "in\n";
		int sub = sqlite3_column_int(stmtg, 0) - 1;
		int month = sqlite3_column_int(stmtg, 1) - 1;
		if (sub >= ms[month].msub.size())
			ms[month].msub.resize(5);
		char kind = sqlite3_column_text(stmtg, 2)[0];
		int value = sqlite3_column_int(stmtg, 3);
		if (kind == 'p')
			ms[month].msub[sub].valueP = value;
		else if (kind == 'h')
			ms[month].msub[sub].valueH = value;
		else if (kind == 'o')
			ms[month].msub[sub].valueSH = value;
	}
	sqlite3_finalize(stmtg);
	return ms;
}
std::vector<bool> sqlite::status_salaries(int teacher_id)
{
	std::vector<bool> forsal(config::months);
	std::string sqlgrade = R"(
								SELECT month, status FROM salary_table
								WHERE teacher_id = 
							 )";
	sqlgrade += std::to_string(teacher_id) + ';';
	sqlite3_stmt* stmt;
	sqlite3_prepare_v2(db, sqlgrade.c_str(), -1, &stmt, nullptr);
	while (sqlite3_step(stmt) == SQLITE_ROW)
	{
		int month = sqlite3_column_int(stmt, 0) - 1;
		forsal[month] = bool(sqlite3_column_int(stmt, 1));
	}
	sqlite3_finalize(stmt);
	return forsal;
}
std::vector<data_person> sqlite::load_students()
{
	std::vector<data_person> dpv;
	sqlite3_stmt* stmt;
	std::string sql = R"(
							SELECT ID, name, age, level, tuition, paid FROM students;
						)";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	while (sqlite3_step(stmt) == SQLITE_ROW)
	{
		data_person dp;
		dp.id = sqlite3_column_int(stmt, 0);
		dp.kp = serper::student;
		dp.name = (const char*)sqlite3_column_text(stmt, 1);
		dp.age = sqlite3_column_int(stmt, 2);
		dp.clas = sqlite3_column_int(stmt, 3);
		dp.tuf = sqlite3_column_int(stmt, 4);
		dp.paid = sqlite3_column_int(stmt, 5);
		dp.forpres = get_attendance(dp.id);
		dp.ms = get_grades(dp.id);
		dpv.push_back(dp);
	}
	sqlite3_finalize(stmt);
	return dpv;
}
std::vector<data_person> sqlite::load_teachers()
{
	std::vector<data_person> dpv;
	sqlite3_stmt* stmt;
	std::string sql = R"(
							SELECT ID, name, age, salary FROM teachers;
						)";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	while (sqlite3_step(stmt) == SQLITE_ROW)
	{
		data_person dp;
		dp.id = sqlite3_column_int(stmt, 0);
		dp.kp = serper::teatcher;
		dp.name = (const char*)sqlite3_column_text(stmt, 1);
		dp.age = sqlite3_column_int(stmt, 2);
		dp.salary = sqlite3_column_int(stmt, 3);
		dp.forpres = get_attendance(dp.id);
		dp.forsal = status_salaries(dp.id);
		dpv.push_back(dp);
	}
	sqlite3_finalize(stmt);
	return dpv;
}
std::unique_ptr<person> sqlite::mapper_student(data_person dp)
{
	std::unique_ptr<person> p = std::make_unique<student>(dp.id, dp.name, dp.age, dp.clas);
	p->paidf(dp.paid);
	for (int i = 0; i < config::months; i++)
	{
		for (int j = 0; j < 30; j++)
		{
			if (dp.forpres[i].forpresday[j])
				p->addpresentday(i + 1, j + 1);
		}
		grades g;
		g.p.resize(dp.ms[i].msub.size());
		g.h.resize(dp.ms[i].msub.size());
		g.sh.resize(dp.ms[i].msub.size());
		for (int j = 0; j < dp.ms[i].msub.size(); j++)
		{
			g.p[j] = dp.ms[i].msub[j].valueP;
			g.h[j] = dp.ms[i].msub[j].valueH;
			g.sh[j] = dp.ms[i].msub[j].valueSH;
		}
		vardegandsal v;
		v.clas = dp.clas;
		v.month = i + 1;
		v.degree = g.p;
		v.kd = kindDegree::paper;
		p->addDegreeORsalary(v);
		v.degree = g.h;
		v.kd = kindDegree::homeW;
		p->addDegreeORsalary(v);
		v.degree = g.sh;
		v.kd = kindDegree::oral;
		p->addDegreeORsalary(v);
	}
	return move(p);
}
std::unique_ptr<person> sqlite::mapper_teacher(data_person dp)
{
	std::unique_ptr<person> p = std::make_unique<teatcher>(dp.id, dp.name, dp.age, dp.salary);
	for (int i = 0; i < config::months; i++)
	{
		for (int j = 0; j < 30; j++)
		{
			if (dp.forpres[i].forpresday[j])
				p->addpresentday(i + 1, j + 1);
		}
		if (dp.forsal[i])
		{
			vardegandsal v;
			v.month = i + 1;
			p->addDegreeORsalary(v);
		}
	}
	return move(p);
}
std::unique_ptr<person> sqlite::mapper(data_person dp)
{
	return (dp.kp == serper::student) ? mapper_student(dp) : mapper_teacher(dp);
}
std::vector<std::unique_ptr<person>> sqlite::load()
{
	auto teacher = load_teachers();
	std::vector<data_person> dpv = load_students();
	//std::cout << "here\n";
	dpv.insert(dpv.end(), teacher.begin(), teacher.end());
	std::vector<std::unique_ptr<person>> pv;
	for (int i = 0; i < dpv.size(); i++)
		pv.push_back(mapper(dpv[i]));
	return pv;
}