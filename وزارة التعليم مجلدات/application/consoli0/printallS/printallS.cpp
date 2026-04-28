#include "printallS.h"
#include "alltypesf/alltypes.h"
#include <iostream>
using namespace std;
data_bag printallS::mainI(data_bag_rec dbr)
{
	data_bag db;
	cout << "Enter 0 for ID if you want print all students \n";
	cout << "Enter ID : ";
	cin >> db.id;
	if (db.id == 0)
	{
		cout << "If you want show all classes choise 0 for class\n";
		cout << "Enter class : ";
		cin >> db.clas;
	}
	cout << "If you want to show all grade's months choise 0 for month\n";
	cout << "Enter month : ";
	cin >> db.month;
	return db;
}