#include "deleteperson.h"
#include "alltypesf/alltypes.h"
#include <iostream>
using namespace std;
data_bag deleteperson::mainI(data_bag_rec dbr)
{
	data_bag db;
	cout << "Enter ID of person : ";
	cin >> db.id;
	return db;
}