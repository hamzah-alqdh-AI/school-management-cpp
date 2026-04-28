#pragma once
#include <string>
#include <memory>
#include <controller/controller.h>
#include "factory/factory.h"
class person;
class factory;
enum class editF;
enum class serper;
enum class req;
enum class kindDegree;
struct data_editor;
class storage;
struct vardegandsal;
class service
{
	int id = 0;
	std::string name = "";
	int age = 0;
	int salary = 0;
	int clas = 0;
	std::unique_ptr<person> p;
	std::unique_ptr<factory> fac;
	int depth = 0;
	int counter = 0;
	int cre = 0;
	int should = 0;
	std::unique_ptr<controller> cont;
	bool datatrue();
	bool edittrue(std::string newth, editF kind);
	void editfile(data_editor de);
public:
	service();
	void make_person(storage& s, std::string gname, int gage, int gsalary, int gclas);
	serper retkind(int id);
	void adddegorsal(int id, vardegandsal x);
	void delANDedi(req r, int id, std::string newthing, editF kind);
	int retclass(int id);
	void addpresentday(int month, int day, int id);
	void presentall_S(int month, int day, int clas);
	void presentall_T(int month, int day);
	void addgradeall(int month, int clas, kindDegree kd);
	void getsalaryall(int month);
	void printallS(int id, int clas, int month);
	void printallT(int id);
	void paidf(int id, int p);
	void printpresS(int clas, int month);
	void printpresT(int month);
	void loadall();
	void call();
	void show();
	void showtreeid();
};