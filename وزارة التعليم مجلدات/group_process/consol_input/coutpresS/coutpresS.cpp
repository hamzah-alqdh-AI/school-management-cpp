#include <iostream>
#include "coutpresS.h"
using namespace std;
dataEmer coutpresS::cinn(datarec dr)
{
	cout << dr.id << " : " << dr.name  << " class : " << dr.clas << " month : " << dr.month << endl;
	for (int i = 0; i < dr.forpres.size(); i++)
	{
		cout << " '" << i + 1 << "/";
		if(dr.forpres[i])
			cout << "y'";
		else
			cout << "n'";
	}
	cout << endl;
	dataEmer de;
	return de;
}