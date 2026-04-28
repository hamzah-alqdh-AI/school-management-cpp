#include "presorabst.h"
#include "personf/teatcherf/teatcher.h"
#include "consol_input/coutpresT/coutpresT.h"
#include "consol_input/justprint.h"
#include "backdoor/change.h"
#include <iostream>
presorabst::presorabst(int month)
{
	month0 = month;
}
void presorabst::rec(teatcher& t, consolI& ci)
{
	dr.id = t.retid();
	dr.name = t.retname();
	dr.age = t.retage();
	dr.month = month0;
	dr.forpres = t.getpresent(month0);
	de = ci.cinn(dr);
}
void presorabst::rec(student& s, consolI& ci)
{
	
}