#pragma once
#include <string>
struct data_bag_student
{
	int id;
	std::string name;
	int age;
	int level;
	int tuition;
	int paid;
};
struct data_bag_teacher
{
	int id;
	std::string name;
	int age;
	int salary;
};
struct data_bag_attendance
{
	int person_id;
	int month;
	int day;
	int status;
};
struct data_bag_grade
{
	int student_id;
	int subject_id;
	int month;
	char kind_grade;
	int grade_value;
};
struct data_bag_salary
{
	int teacher_id;
	int month;
	int status;
};