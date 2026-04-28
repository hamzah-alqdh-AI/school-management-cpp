#include "controller.h"
#include "MIDf/MID.h"
#include <iostream>
controller::controller()
{
	mht = std::make_unique<MHT>();
	root = std::make_unique<treeID>();
	root = nullptr;
}
void controller::insertperson(std::unique_ptr<person> p)
{
	mht->insertready(move(p));
}
void controller::deleteperson(int id)
{
	mht->deleteperson(id);
}
person* controller::searchbyref(int id)
{
	return mht->searchbyref(id);
}
serper controller::retkind(int id)
{
	return mht->retkind(id);
}
unique_ptr<treeID>& controller::retroot()
{
	return root;
}
int controller::retclass(int id)
{
	return mht->retclass(id);
}
void controller::adddegreeORsal(int id, vardegandsal x)
{
	searchbyref(id)->addDegreeORsalary(x);
}
void controller::editor(int id, string newthing, editF kind)
{
	searchbyref(id)->editor(newthing, kind);
}
void controller::addpresentday(int month, int day, int id)
{
	searchbyref(id)->addpresentday(month, day);
}
void controller::loopall(reception& rec, consolI& ci)
{
	mht->loopall(rec, ci);
}
void controller::show()
{
	mht->show();
}