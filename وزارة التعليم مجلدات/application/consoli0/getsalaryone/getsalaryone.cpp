#include "getsalaryone.h"
#include "alltypesf/alltypes.h"
#include <iostream>
using namespace std;
data_bag getsalaryone::mainI(data_bag_rec dbr)
{
	data_bag db;
	cout << "Enter monthly salary: ";
	cin >> db.month;
	return db;
}