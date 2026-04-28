#include <iostream>
#include "cinsalary.h"
using namespace std;
dataEmer cinsalary::cinn(datarec dr)
{
	cout << "Tatcher : " << dr.name << endl;
	cout << "ID : " << dr.id << endl;
	cout << dr.justprint << dr.justprintsal << endl;
	cout << "Give it y/n : ";
	dataEmer de;
	cin >> de.pres;
	return de;
}