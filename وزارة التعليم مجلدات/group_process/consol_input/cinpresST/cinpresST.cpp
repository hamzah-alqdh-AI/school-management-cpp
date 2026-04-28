#include <iostream>
#include "cinpresST.h"
using namespace std;
dataEmer cinpresST::cinn(datarec dr)
{
	dataEmer de;
	cout << dr.kindper << dr.name <<" has id : " << dr.id << endl << "present or absent y / n\n";
	cin >> de.pres;
	return de;
}