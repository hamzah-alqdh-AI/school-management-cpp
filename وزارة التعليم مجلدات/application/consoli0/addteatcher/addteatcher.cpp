#include "addteatcher.h"
#include "alltypesf/alltypes.h"
#include <iostream>
using namespace std;
subject addteatcher::cinsub()
{
	int i;
	cout << "quraan 0, islamic 1, history 2, math 3, physic 4\n";
	cout << "enter number of subject : ";
	cin >> i;
	return subject(i);
}
data_bag addteatcher::mainI(data_bag_rec dbr)
{
	data_bag db;
	cout << "Enter name teatcher : ";
	cin.ignore();
	getline(cin, db.name);
	cout << "Enter age : ";
	cin >> db.age;
	cout << "enter subject : ";
	db.sub = cinsub();
	cout << "enter salary : ";
	cin >> db.salary;
	return db;
}