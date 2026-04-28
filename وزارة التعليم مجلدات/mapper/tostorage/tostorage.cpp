#include "tostorage.h"
#include "personf/person.h"
#include "personf/teatcherf/teatcher.h"
#include <iostream>
data_person tostorage::change(const person& p)
{
	//std::cout << p.retname() << '\n';
	data_person dp;
	dp.kp = p.retkind();
	dp.id = p.retid();
	dp.name = p.retname();
	dp.age = p.retage();
	int sm = p.retsizemonth();
	dp.forpres.resize(sm);
	dp.ms.resize(sm);
	for (int i = 1; i <= sm; i++)
		dp.forpres[i - 1].forpresday = p.getpresent(i);
	if(dp.kp == serper::teatcher)
	{
		dp.salary = p.retsalary();
		dp.salap.resize(sm);
		dp.forsal.resize(sm);
		for (int i = 1; i <= sm; i++)
			dp.salap[i - 1] = p.retsalaryafterpresent(i);
		dp.forsal = p.retgetallsal();
	}
	if (dp.kp == serper::student)
	{
		dp.clas = p.retclass();
		dp.tuf = p.rettuf();
		dp.paid = p.retpaid();
		for (int i = 0; i < sm; i++)
		{
			const auto& subm = p.retsubm(i);
			dp.ms[i].msub.resize(subm.size());
			for (int j = 0; j < subm.size(); j++)
			{
				dp.ms[i].msub[j] = subm[j];
			}
		}
	}
	return dp;
}