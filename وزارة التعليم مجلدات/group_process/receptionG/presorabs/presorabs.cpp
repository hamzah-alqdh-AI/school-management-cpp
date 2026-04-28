#include "presorabs.h"
#include "personf/studentf/student.h"
#include "consol_input/coutpresS/coutpresS.h"
#include "consol_input/justprint.h"
#include "backdoor/change.h"
#include <iostream>
presorabs::presorabs(int clas, int month)
{
	clas0 = clas;
	month0 = month; 
}
void presorabs::rec(teatcher& t, consolI& ci)
{
}
void presorabs::rec(student& s, consolI& ci)
{
	std::cout << clas0 << std::endl << s.retclass() << std::endl;
	if (clas0 == s.retclass())
	{
		dr.id = s.retid();
		dr.name = s.retname();
		dr.age = s.retage();
		dr.clas = s.retclass();
		dr.month = month0;
		dr.forpres = s.getpresent(month0);
		de = ci.cinn(dr);
	}	
}