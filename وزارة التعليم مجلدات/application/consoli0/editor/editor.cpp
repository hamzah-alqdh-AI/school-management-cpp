#include "editor.h"
#include "alltypesf/alltypes.h"
#include <iostream>
using namespace std;
data_bag editor::mainI(data_bag_rec dbr)
{
	data_bag db;
	cout << "name 1, age 2, clas 3, salary 4\n";
	cout << "Enter kind editor : ";
	int edit;
	cin >> edit;
	db.ef = editF(edit);
	cout << "Enter new editor : ";
	cin >> db.newthing;
	cout << "Enter ID : ";
	cin >> db.id;
	return db;
}