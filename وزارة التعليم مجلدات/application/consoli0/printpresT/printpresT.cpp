#include "printpresT.h"
#include "alltypesf/alltypes.h"
#include <iostream>
using namespace std;
data_bag printpresT::mainI(data_bag_rec dbr)
{
	data_bag db;
	cout << "Enter month : ";
	cin >> db.month;
	return db;
}