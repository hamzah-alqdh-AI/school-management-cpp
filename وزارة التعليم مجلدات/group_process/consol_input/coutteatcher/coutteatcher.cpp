#include <iostream>
#include "coutteatcher.h"
using namespace std;
dataEmer coutteatcher::cinn(datarec dr)
{
	cout << "---------------------\n";
	cout << dr.name << " " << dr.id << " : " << dr.age << endl;
	cout << "His salary : " << dr.justprintsal << endl;
	for (int i = 0; i < dr.forsal.size(); i++)
	{
		cout << "MONTH " << i + 1 << " salar after present : " << dr.salAP[i];
		if (dr.forsal[i])
			cout << " : yes\n";
		else
			cout << " : no\n";
	}
	cout << "------------------------------------\n";
	dataEmer de;
	return de;
}