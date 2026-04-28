#pragma once
#include <memory>
#include "personf/person.h"
#include "hash_table/hash_table.h"
#include "MIDf/MID.h"
class reception;
class consolI;
enum class serper;
struct vardegandsal;
class controller
{
	std::unique_ptr<MHT> mht;
	std::unique_ptr<treeID> root;
public:
	controller();
	void insertperson(std::unique_ptr<person> p);
	void deleteperson(int id);
	person* searchbyref(int id);
	serper retkind(int id);
	std::unique_ptr<treeID>& retroot();
	int retclass(int id);
	void adddegreeORsal(int id, vardegandsal x);
	void editor(int id, std::string newthing, editF kind);
	void addpresentday(int month, int day, int id);
	void loopall(reception& rec, consolI& ci);
	void show();
	~controller() = default;
};
