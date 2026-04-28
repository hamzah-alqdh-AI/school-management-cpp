#include "addgradeone.h"
#include "alltypesf/alltypes.h"
#include <iostream>
using namespace std;
data_bag addgradeone::mainI(data_bag_rec dbr)
{
	data_bag db;
	db.grade.resize(dbr.grade.size());
	cout << "Enter month : ";
	cin >> db.month;
	cout << "Paper 1, Homework 2,ORal 3\nEnter kindgrade : ";
	cin >> db.kindgrade;
	cout << "quraan 0, islamic 1, history 2, math 3, physic 4\n";
	for (int i = 0; i < db.grade.size(); i++)
	{
		cout << "Enter grade sub : " << i << " : ";
		cin >> db.grade[i];
	}
	return db;
}