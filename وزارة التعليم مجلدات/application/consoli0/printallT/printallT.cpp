#include "printallT.h"
#include "alltypesf/alltypes.h"
#include <iostream>
using namespace std;
data_bag printallT::mainI(data_bag_rec dbr)
{
	data_bag db;
	cout << "Enter 0 for ID if you want print all teatcher \n";
	cout << "Enter ID : ";
	cin >> db.id;
	return db;
}