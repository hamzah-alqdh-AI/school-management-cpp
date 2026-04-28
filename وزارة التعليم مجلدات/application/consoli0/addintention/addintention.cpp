#include "addintention.h"
#include <iostream>
#include <alltypesf/alltypes.h>
using namespace std;
request_intention addintintion::cinreq()
{
	cout << "add_teatcher 0\nadd_student 1\ndelete_person 2\nadd_grade_one 3\nadd_grade_all 4\ngetsalary_one 5\nget_salary_all 6\neditor 7\npresent_one 8\npresent_student 9\npresent_teatcher 10\nprint_student_all 11\npay_tuf 12\nprint_teatcher 13\nprintpresS 14\nprintpresT 15\n";
	cout << "Enter number of your request : ";
	int req;
	cin >> req;
	return request_intention(req);
}
data_bag addintintion::mainI(data_bag_rec dbr)
{
	data_bag db;
	db.ri = cinreq();
	return db;
}