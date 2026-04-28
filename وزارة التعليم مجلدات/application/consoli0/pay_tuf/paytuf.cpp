#include "paytuf.h"
#include "alltypesf/alltypes.h"
#include <iostream>
using namespace std;
data_bag paytuf::mainI(data_bag_rec dbr)
{
	data_bag db;
	cout << "Enter ID of person : ";
	cin >> db.id;
	cout << "Enter how pay : ";
	cin >> db.tuf;
	return db;
}