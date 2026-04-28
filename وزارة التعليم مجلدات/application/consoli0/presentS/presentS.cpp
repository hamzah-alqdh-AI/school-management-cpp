#include "presentS.h"
#include "alltypesf/alltypes.h"
#include <iostream>
using namespace std;
data_bag presentS::mainI(data_bag_rec dbr)
{
	data_bag db;
	cout << "Enter month : ";
	cin >> db.month;
	cout << "Enter day : ";
	cin >> db.day;
	cout << "Enter class : ";
	cin >> db.clas;
	return db;
}