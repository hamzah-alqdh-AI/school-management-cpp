#include "tables.h"
#include <string>
void tables::make_table_student(sqlite3* db)
{
	std::string sql = R"(
							CREATE TABLE IF NOT EXISTS students
							(
								ID INTEGER PRIMARY KEY NOT NULL,
								name TEXT NOT NULL,
								age INTEGER NOT NULL CHECK(age > 3 AND age < 100),
								level INTEGER NOT NULL CHECK(level > 0 AND level < 13),
								tuition INTEGER NOT NULL,
								paid INTEGER NOT NULL DEFAULT 0 CHECK(paid <= tuition)
							);
						)";
	char* errmsg = nullptr;
	sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errmsg);
}
void tables::make_table_subject(sqlite3* db)
{
	std::string sql = R"(
							CREATE TABLE IF NOT EXISTS subjects
							(
								ID INTEGER PRIMARY KEY NOT NULL CHECK(ID > 0 AND ID < 6),
								name TEXT NOT NULL CHECK (name IN('quraan', 'islamic', 'history', 'math', 'physic'))
							);
						)";
	char* errmsg = nullptr;
	sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errmsg);
}
void tables::add_subject(sqlite3* db, std::string namesub)
{
	sqlite3_stmt* stmt;
	std::string sql = R"(
							INSERT OR IGNORE INTO subjects (name)
							VALUES (?);
						)";
	sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
	sqlite3_bind_text(stmt, 1, namesub.c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_step(stmt);
	sqlite3_finalize(stmt);
}
void tables::add_all_subjects(sqlite3* db)
{
	add_subject(db, "quraan");
	add_subject(db, "islamic");
	add_subject(db, "history");
	add_subject(db, "math");
	add_subject(db, "physic");
}
void tables::make_table_teacher(sqlite3* db)
{
	std::string sql = R"(
							CREATE TABLE IF NOT EXISTS teachers
							(
								ID INTEGER PRIMARY KEY NOT NULL,
								name TEXT NOT NULL,
								age INTEGER NOT NULL CHECK(age > 18 AND age < 100),
								salary INTEGER NOT NULL
							);
						)";
	char* errmsg = nullptr;
	sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errmsg);
}
void tables::mk_enrollment_student_subject(sqlite3* db)
{
	std::string sql = R"(CREATE TABLE IF NOT EXISTS enrollment_s_s 
							(
								 student_id INTEGER NOT NULL,
								 subject_id INTEGER NOT NULL,
								 PRIMARY KEY (student_id, subject_id),
								 FOREIGN KEY (student_id) REFERENCES students(ID) ON DELETE CASCADE,
								 FOREIGN KEY (subject_id) REFERENCES subjects(ID)
							);
						)";
	char* err_mssg = nullptr;
	sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &err_mssg);
}
void tables::make_grade_table(sqlite3* db)
{
	std::string sql = R"(
							CREATE TABLE IF NOT EXISTS grade_table
							(
								student_id INTEGER NOT NULL,
								subject_id INTEGER NOT NULL,
								month INTEGER NOT NULL CHECK (month > 0 AND month < 13),
								kind_grade TEXT NOT NULL CHECK (kind_grade IN('o', 'h', 'p')),
								grade_value INTEGER DEFAULT 0 CHECK(grade_value >= 0),
								PRIMARY KEY (month, student_id, subject_id, kind_grade),
								FOREIGN KEY (student_id) REFERENCES students(ID) ON DELETE CASCADE,
								FOREIGN KEY (subject_id) REFERENCES subjects(ID)
							);
						)";
	char* err_mssg = nullptr;
	sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &err_mssg);
}
void tables::make_salary_table(sqlite3* db)
{
	std::string sql = R"(
							CREATE TABLE IF NOT EXISTS salary_table
							(
								teacher_id INTEGER NOT NULL,
								month INTEGER NOT NULL CHECK (month > 0 AND month < 13),
								status INTEGER NOT NULL DEFAULT 0 CHECK(status IN (0, 1)),
								FOREIGN KEY (teacher_id) REFERENCES teachers(ID) ON DELETE CASCADE,
								PRIMARY KEY (teacher_id, month)
							);
						)";
	char* err_mssg = nullptr;
	sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &err_mssg);
}
void tables::make_table_attendance(sqlite3* db)
{
	std::string sql = R"(
							CREATE TABLE IF NOT EXISTS attendance
							(
								person_id INTEGER NOT NULL,
								month INTEGER NOT NULL CHECK(month > 0 AND month < 13),
								day INTEGER NOT NULL CHECK(day > 0 AND day < 31),
								status INTEGER NOT NULL CHECK(status IN (0, 1)),
								PRIMARY KEY (person_id, month, day)
							);
						)";
	char* err_mssg = nullptr;
	sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &err_mssg);
}
void tables::make_tables(sqlite3* db)
{
	make_table_student(db);
	make_table_subject(db);
	make_table_teacher(db);
	mk_enrollment_student_subject(db);
	make_grade_table(db);
	make_salary_table(db);
	make_table_attendance(db);
	add_all_subjects(db);
}