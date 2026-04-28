#include "present.h"
#include <iostream>
#include "alltypesf/alltypes.h"
using namespace std;
data_bag present::mainI(data_bag_rec dbr)
{
	data_bag db;
	cout << "ENter ID : ";
	cin >> db.id;
	cout << "Enter  month : ";
	cin >> db.month;
	cout << "Enter day : ";
	cin >> db.day;
	cout << "Enter present y/n : ";
	char pres;
	cin >> pres;
	if(pres == 'y')
		db.present = true;
	else
		db.present = false;
	return db;
}