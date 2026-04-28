#pragma once
#include "sqlite\data_bag_sql.h"
#include "sqlite\sqlite3\sqlite3.h"
#include <string>
class add_to_table
{
	sqlite3* db;
public:
	add_to_table();
	~add_to_table();
	void add_student(data_bag_student dbs);
	void add_teacher(data_bag_teacher dbt);
	void add_stu_sub(int student_id, int subject_id);
	void record_attendance(data_bag_attendance dba);
	void add_grade(data_bag_grade dbg);
	void add_salary_record(int teacher_id, int month, int status);
	void update_name_student(int student_id, std::string newname);
	void update_name_teacher(int teacher_id, std::string newname);
	void update_grade(data_bag_grade dbg);
	void update_attendance(data_bag_attendance dba);
	void update_status_salary(data_bag_salary dbs);
	void delete_student(int student_id);
	void delete_teacher(int teacher_id);
	void test();
};