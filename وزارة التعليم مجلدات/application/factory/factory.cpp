#include "factory.h"
#include "personf/studentf/student.h"
#include "personf/teatcherf/teatcher.h"
#include <iostream>
using std::string;
using std::unique_ptr;
using std::make_unique;
factory::factory(unique_ptr<treeID>& root, string gname, int gage, int gsalary, int gclas, int& depth, int& counter, int& cre, int& should)
{
	d = make_unique<MTID>();
	int id = 0;
	if (!gclas)
	{
		id = d->makeID(root, 1000, gname, gclas, depth, counter, cre, should);
		p = make_unique<teatcher>(id, gname, gage, gsalary);
		return;
	}
	id = d->makeID(root, 2000, gname, gclas, depth, counter, cre, should);
	p = make_unique<student>(id, gname, gage, gclas);
}
person* factory::retpersonstorage()
{
	return p.get();;
}
unique_ptr<person> factory::retperson()
{
	return move(p);
}