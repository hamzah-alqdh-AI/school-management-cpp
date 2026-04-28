#include "addgradeall.h"
#include "alltypesf/alltypes.h"
#include <iostream>
using namespace std;
data_bag addgradeall::mainI(data_bag_rec dbr)
{
	data_bag db;
	cout << "Enter month : ";
	cin >> db.month;
	cout << "Paper 1, Homework 2,ORal 3\nEnter kindgrade : ";
	cin >> db.kindgrade;
	cout << "Enter class : ";
	cin >> db.clas;
	return db;
}