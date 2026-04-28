#include "printpresS.h"
#include "alltypesf/alltypes.h"
#include <iostream>
using namespace std;
data_bag printpresS::mainI(data_bag_rec dbr)
{
	data_bag db;
	cout << "Enter class : ";
	cin >> db.clas;
	cout << "Enter month : ";
	cin >> db.month;
	return db;
}