#include "presentT.h"
#include "alltypesf/alltypes.h"
#include <iostream>
using namespace std;
data_bag presentT::mainI(data_bag_rec dbr)
{
	data_bag db;
	cout << "Enter month : ";
	cin >> db.month;
	cout << "Enter day : ";
	cin >> db.day;
	return db;
}