#pragma once
#include <string>
#include "sqlite\sqlite3\sqlite3.h"
class tables
{
	void make_table_student(sqlite3* db);
	void make_table_teacher(sqlite3* db);
	void make_table_subject(sqlite3* db);
	void add_subject(sqlite3* db, std::string namesub);
	void add_all_subjects(sqlite3* db);
	void mk_enrollment_student_subject(sqlite3* db);
	void make_grade_table(sqlite3* db);
	void make_salary_table(sqlite3* db);
	void make_table_attendance(sqlite3* db);
public:
	void make_tables(sqlite3* db);
};