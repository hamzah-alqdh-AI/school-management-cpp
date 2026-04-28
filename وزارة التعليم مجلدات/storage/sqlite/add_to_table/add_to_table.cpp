#include "add_to_table.h"
#include "iostream"
add_to_table::add_to_table()
{
	if(sqlite3_open("data/school.db", &db) != SQLITE_OK)
		return;
	sqlite3_exec(db, "PRAGMA foreign_keys = ON", nullptr, nullptr, NULL);
}
add_to_table::~add_to_table()
{
	sqlite3_close(db);
}
void add_to_table::add_student(data_bag_student dbs)
{
	sqlite3_stmt* stmt;
	std::string sql = R"(
							INSERT INTO students (ID, name, age, level, tuition)
							VALUES (?, ?, ?, ?, ?);
						)";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_int(stmt, 1, dbs.id);
	sqlite3_bind_text(stmt, 2, dbs.name.c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_int(stmt, 3, dbs.age);
	sqlite3_bind_int(stmt, 4, dbs.level);
	sqlite3_bind_int(stmt, 5, dbs.tuition);
	int result = sqlite3_step(stmt);
	if (result != SQLITE_DONE)
		std::cout << "Error: " << sqlite3_errmsg(db) << "\n";
	sqlite3_finalize(stmt);
	int subs;
	if (dbs.level < 7)
		subs = 3;
	else
		subs = 5;
	for (int i = 1; i <= subs; i++)
		add_stu_sub(dbs.id, i);
}
void add_to_table::add_teacher(data_bag_teacher dbt)
{
	
	sqlite3_stmt* stmt;
	std::string sql = R"(
							INSERT INTO teachers (ID, name, age, salary)
							VALUES (?, ?, ?, ?);
						)";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_int(stmt, 1, dbt.id);
	sqlite3_bind_text(stmt, 2, dbt.name.c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_int(stmt, 3, dbt.age);
	sqlite3_bind_int(stmt, 4, dbt.salary);
	int result = sqlite3_step(stmt);
	if (result != SQLITE_DONE)
		std::cout << "Error: " << sqlite3_errmsg(db) << "\n";
	sqlite3_finalize(stmt);
}
void add_to_table::add_stu_sub(int student_id, int subject_id)
{
	if (subject_id < 1 || subject_id > 5)
		return;
	sqlite3_stmt* stmt;
	std::string sql = R"(
							INSERT INTO enrollment_s_s (student_id, subject_id)
							VALUES (?, ?);
						)";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_int(stmt, 1, student_id);
	sqlite3_bind_int(stmt, 2, subject_id);
	int result = sqlite3_step(stmt);
	if (result != SQLITE_DONE)
		std::cout << "Error: " << sqlite3_errmsg(db) << "\n";
	sqlite3_finalize(stmt);
}
void add_to_table::record_attendance(data_bag_attendance dba)
{
	if (dba.day < 1 || dba.day > 30 || dba.month < 1 || dba.month > 12 || dba.status < 0 || dba.status > 1)
		return;
	sqlite3_stmt* stmt;
	std::string sql = R"(
							INSERT INTO attendance (person_id, month, day, status)
							VALUES (?, ?, ?, ?);
						)";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_int(stmt, 1, dba.person_id);
	sqlite3_bind_int(stmt, 2, dba.month);
	sqlite3_bind_int(stmt, 3, dba.day);
	sqlite3_bind_int(stmt, 4, dba.status);
	int result = sqlite3_step(stmt);
	if (result != SQLITE_DONE)
		std::cout << "Error: " << sqlite3_errmsg(db) << "\n";
	sqlite3_finalize(stmt);
}
void add_to_table::add_grade(data_bag_grade dbg)
{
	if (dbg.subject_id < 1 || dbg.subject_id > 5 || dbg.grade_value < 0 || dbg.grade_value > 60 || dbg.month < 1 || dbg.month > 12)
		return;
	if (dbg.kind_grade != 'p' && dbg.kind_grade != 'h' && dbg.kind_grade != 'o')
		return;
	sqlite3_stmt* stmt;
	std::string sql = R"(
							INSERT INTO grade_table (student_id, subject_id, month, kind_grade, grade_value)
							VALUES (?, ?, ?, ?, ?);
						)";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_int(stmt, 1, dbg.student_id);
	sqlite3_bind_int(stmt, 2, dbg.subject_id);
	sqlite3_bind_int(stmt, 3, dbg.month);
	std::string kind(1, dbg.kind_grade);
	sqlite3_bind_text(stmt, 4, kind.c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_int(stmt, 5, dbg.grade_value);
	int result = sqlite3_step(stmt);
	if (result != SQLITE_DONE)
		std::cout << "Error: " << sqlite3_errmsg(db) << "\n";
	sqlite3_finalize(stmt);
}
void add_to_table::add_salary_record(int teacher_id, int month, int status)
{
	if (month < 1 || month > 12 || status < 0 || status > 1)
		return;
	sqlite3_stmt* stmt;
	std::string sql = R"(
							INSERT INTO salary_table (teacher_id, month, status)
							VALUES (?, ?, ?);
						)";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_int(stmt, 1, teacher_id);
	sqlite3_bind_int(stmt, 2, month);
	sqlite3_bind_int(stmt, 3, status);
	int result = sqlite3_step(stmt);
	if (result != SQLITE_DONE)
		std::cout << "Error: " << sqlite3_errmsg(db) << "\n";
	sqlite3_finalize(stmt);
}
void add_to_table::update_name_student(int student_id, std::string newname)
{
	sqlite3_stmt* stmt;
	std::string sql = "UPDATE students SET name = ? WHERE ID = ?;";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_text(stmt, 1, newname.c_str(), -1, SQLITE_TRANSIENT);
	int r = sqlite3_step(stmt);
	if (r != SQLITE_DONE)
		std::cout << "error: " << sqlite3_errmsg(db) << "\n";
	sqlite3_finalize(stmt);
}
void add_to_table::update_name_teacher(int teacher_id, std::string newname)
{
	sqlite3_stmt* stmt;
	std::string sql = "UPDATE teachers SET name = ? WHERE ID = ?;";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_text(stmt, 1, newname.c_str(), -1, SQLITE_TRANSIENT);
	int r = sqlite3_step(stmt);
	if (r != SQLITE_DONE)
		std::cout << "error: " << sqlite3_errmsg(db) << "\n";
	sqlite3_finalize(stmt);
}
void add_to_table::update_grade(data_bag_grade dbg)
{
	sqlite3_stmt* stmt;
	std::string sql = R"(
							UPDATE grade_table
							SET grade_value = ?
							WHERE student_id = ?
							AND subject_id = ?
							AND month = ?
							AND kind_grade = ?;
						 )";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_int(stmt, 1, dbg.grade_value);
	sqlite3_bind_int(stmt, 2, dbg.student_id);
	sqlite3_bind_int(stmt, 3, dbg.subject_id);
	sqlite3_bind_int(stmt, 4, dbg.month);
	std::string k(1, dbg.kind_grade);
	sqlite3_bind_text(stmt, 5, k.c_str(), -1, SQLITE_TRANSIENT);
	int r = sqlite3_step(stmt);
	if (r != SQLITE_DONE)
		std::cout << "error: " << sqlite3_errmsg(db) << "\n";
	sqlite3_finalize(stmt);
}
void add_to_table::update_attendance(data_bag_attendance dba)
{
	sqlite3_stmt* stmt;
	std::string sql = R"(
							UPDATE attendance
							SET status = ?
							WHERE person_id = ?
							AND month = ?
							AND day = ?;
						 )";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_int(stmt, 1, dba.status);
	sqlite3_bind_int(stmt, 2, dba.person_id);
	sqlite3_bind_int(stmt, 3, dba.month);
	sqlite3_bind_int(stmt, 4, dba.day);
	int r = sqlite3_step(stmt);
	if (r != SQLITE_DONE)
		std::cout << "error: " << sqlite3_errmsg(db) << "\n";
	sqlite3_finalize(stmt);
}
void add_to_table::update_status_salary(data_bag_salary dbs)
{
	sqlite3_stmt* stmt;
	std::string sql = R"(
							UPDATE salary_table
							SET status = ?
							WHERE teacher_id = ?
							AND month = ?
						 )";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_int(stmt, 1, dbs.status);
	sqlite3_bind_int(stmt, 2, dbs.teacher_id);
	sqlite3_bind_int(stmt, 3, dbs.month);
	int r = sqlite3_step(stmt);
	if (r != SQLITE_DONE)
		std::cout << "error: " << sqlite3_errmsg(db) << "\n";
	sqlite3_finalize(stmt);
}
void add_to_table::delete_student(int student_id)
{
	sqlite3_stmt* stmt;
	std::string sql = R"(
							DELETE FROM attendance 
							WHERE person_id = ?;
						 )";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_int(stmt, 1, student_id);
	int r = sqlite3_step(stmt);
	if (r != SQLITE_DONE)
		std::cout << "error: " << sqlite3_errmsg(db) << "\n";
	sqlite3_finalize(stmt);
	stmt = nullptr;
	sql = R"(
				DELETE FROM students 
				WHERE ID = ?;
			)";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_int(stmt, 1, student_id);
	r = sqlite3_step(stmt);
	if (r != SQLITE_DONE)
		std::cout << "error: " << sqlite3_errmsg(db) << "\n";
	sqlite3_finalize(stmt);
}
void add_to_table::delete_teacher(int teacher_id)
{
	sqlite3_stmt* stmt;
	std::string sql = R"(
							DELETE FROM attendance 
							WHERE person_id = ?;
						 )";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_int(stmt, 1, teacher_id);
	int r = sqlite3_step(stmt);
	if (r != SQLITE_DONE)
		std::cout << "error: " << sqlite3_errmsg(db) << "\n";
	sqlite3_finalize(stmt);
	stmt = nullptr;
	sql = R"(
				DELETE FROM teachers 
				WHERE ID = ?;
			)";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_int(stmt, 1, teacher_id);
	if (r != SQLITE_DONE)
		std::cout << "error: " << sqlite3_errmsg(db) << "\n";
	sqlite3_finalize(stmt);
}
void add_to_table::test()
{
	sqlite3_stmt* stmt;
	std::string sql = R"(
							select s.name,
							sum(case when att.status = 0 then 1 else 0 end) as absent,
							sum(g.grade_value) as sumgrade
							from attendance att
							join students s
							on att.person_id = s.ID
							join grade_table g
							on g.student_id = s.ID
							where  g.month = 1 and att.month = 1
							group by s.ID
							having absent > 1 and sumgrade <
								   (
										select sum(g2.grade_value) / count(DISTINCT g2.student_id)
										from
										(
											select sum(g2.grade_value) as sumgrade2
											from grade_table g2
											where g2.month = 1
											group by g2.student_id
										)
								   )
						)";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	std::cout << "before loop\n";
	while (sqlite3_step(stmt) == SQLITE_ROW)
	{
		std::string name = (const char*)sqlite3_column_text(stmt, 0);
		int m1 = 0;//sqlite3_column_int(stmt, 1);
		//std::cout << "after loop\n";
		//std::string subname = (const char*)sqlite3_column_text(stmt, 4);
		std::cout << name << " : " << m1 << '\n';
	}
}