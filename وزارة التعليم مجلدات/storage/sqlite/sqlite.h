#pragma once
#include "sqlite3\sqlite3.h"
#include "storage.h"
#include <memory>
class person;
class add_to_table;
class sqlite : public storage
{
	sqlite3* db = nullptr;
	std::unique_ptr<add_to_table> add;
	void main_save_student(const data_person& dp);
	void save_grade(const data_person& dp);
	void save_attendance(const data_person& dp);
	void save_student(const data_person& dp);
	void main_save_teacher(const data_person& dp);
	void save_salary(const data_person& dp);
	void save_teacher(const data_person& dp);
	std::vector<forpresmonth> get_attendance(int person_id);
	std::vector<monthNsub> get_grades(int student_id);
	std::vector<bool> status_salaries(int teacher_id);
	std::vector<data_person> load_students();
	std::vector<data_person> load_teachers();
	std::unique_ptr<person> mapper_student(data_person dp);
	std::unique_ptr<person> mapper_teacher(data_person dp);
	std::unique_ptr<person> mapper(data_person dp);
public:
	sqlite();
	~sqlite();
	void save(const data_person& dp) override;
	std::vector<std::unique_ptr<person>> load();
};