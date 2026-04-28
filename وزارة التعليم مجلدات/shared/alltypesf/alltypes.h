#pragma once
#include <vector>
#include <string>
enum class editF
{
	name, age, clas, salary, getsalary, presentday, addgrade1, paid
};
enum class req
{
	deletee, editor
};
enum class serper
{
	teatcher, student, nothing
};
enum class subject
{
	quraan, islamic, history, math, physic
};
enum class kindDegree
{
	nothing, paper, oral, homeW
};
enum class kindproc
{
	present, adddegree, addsalary
};
struct vardegandsal //ÈíÇäÇÊ ÇÖÇİÉ ÇáÏÑÌÇÊ áÚãáíÉ İÑÏíÉ áã äÓÊØÚ ÇÚÇÏÉ ÇÓÊÎÏÇãåÇ İí ÇáÌãÚíÉ
{
	int month = 0;
	int clas = 0;
	kindDegree kd;
	std::vector<int> degree;
};
struct nodesub
{
	subject sub;
	int valueP = 0;  //ÏÑÌÉ ÇáæÑŞí ãä 60
	int valueSH = 0; // ÏÑÌÉ ÇáÔİåí ãä 20
	int valueH = 0; //ÏÑÌÉ ÇáæÇÌÈÇÊ ãä 20
	int total = 0;
};
struct monthNsub
{
	std::vector<nodesub> msub;
};
struct datarec //ÈíÇäÇÊ ÇÓÊŞÈÇá ÇáÚãáíÉ ÇáÌãÚíÉ áİáÊÑÉ ÇáÇÔÎÇÕ ÇáãØáæÈíä İŞØ
{
	int id; // åĞÇ áíÓ ááİáÊÑÉ..İŞØ áØÈÇÚÉ ÑŞã ÇáÂí Ïí ÇËäÇÁ ÌáÈ ÇáÈíÇäÇÊ
	std::vector<int> degree;
	std::string kindper; // äæÚ ÇáÔÎÕ ØÇáÈ Çæ ãÚáã
	std::string name; // åĞÇ áíÓ ááİáÊÑÉ..İŞØ áØÈÇÚÉ ÇáÇÓã ÇËäÇÁ ÌáÈ ÇáÈíÇäÇÊ
	std::string justprint;
	float justprintsal;
	int clas;
	int age;
	std::vector<monthNsub> MNS;
	int month;
	int total;
	int avrage;
	int tuf;
	int paid;
	std::vector<bool> forsal;
	std::vector<float> salAP;
	std::vector<bool> forpres;
};
struct dataEmer  // ÈíÇäÇÊ ÏÇáÉ ÇáØæÇÑÆ ÓÊÍæí ßá ÇáÈíÇäÇÊ æäÎÊÇÑ ãäåÇ ÇáĞí äÑíÏ
{
	std::vector<int> degree; // åĞå íÊã ÓÍÈåÇ İí ßáÇÓ ÇáÏÑÌÇÊ
	char pres; // ÌæÇÈ ÇáÔÎÕ ÍÇÖÑ Çã áÇ æäÓáã ÇáÑÇÊÈ Çã áÇ
	int clas;
	int month;
};
enum class request_intention // äíÉ ÇáØáÈ
{
	add_teatcher, add_student, delete_person, add_grade_one, add_grade_all,
	getsalary_one, get_salary_all, editor, present_one,present_student,
	present_teatcher ,print_S_all, pay_tuf, print_t, print_pres_S,
	print_pres_T
};
struct data_bag // ÍŞíÈÉ ÈíÇäÇÊ ßÇÇãáÉ áÌãíÚ ÇäæÇÚ ÇáÚãáíÇÊ
{
	request_intention ri;
	int id;
	std::string name = "";
	int age = 0;
	int salary = 0;
	subject sub;
	int clas = 0;
	int kindgrade;
	std::vector<int> grade;
	int month;
	int day;
	bool present;
	editF ef;
	std::string newthing;
	int tuf;
};
struct data_bag_rec
{
	std::vector<int> grade;
};