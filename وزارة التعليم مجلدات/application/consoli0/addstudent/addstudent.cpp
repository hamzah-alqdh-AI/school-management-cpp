#include "addstudent.h"
#include "alltypesf/alltypes.h"
#include <iostream>
using namespace std;
data_bag addstudent::mainI(data_bag_rec dbr)
{
	data_bag db;
	cout << "Enter name student : ";
	cin.ignore();
	getline(cin, db.name);
	cout << "Enter age : ";
	cin >> db.age;
	cout << "Enter clas : ";
	cin >> db.clas;
	return db;
}