#pragma once
#include <memory>
#include <vector>
#include <string>
#include "alltypesf/alltypes.h"
#include "presentmonthf/presentmonth.h"
class reception;
class consolI;
class person
{
protected:
	int id;
	std::string name = "";
	int age = 0;
	std::vector<std::unique_ptr<presentmonth>> pm;
public:
	person(int i, std::string n, int a, int cm = 3);
	int retid() const;
	std::string retname() const;
	int retage() const;
	int retsizemonth() const;
	virtual serper retkind() const = 0;
	virtual bool retgetsal(int month) const;
	virtual int retclass() const;
	virtual int retsalary() const;
	virtual void addDegreeORsalary(vardegandsal x) = 0;
	virtual void addpresentday(int month, int day); // œ«·… · Õ÷Ì— «·€Ì«» Ê«·Õ÷Ê— ﬂ· ÌÊ„
	virtual float retsalaryafterpresent(int month) const;// œ«·…  Õ”» «·—« » »⁄œ Œ’„ «Ì«„ «·€Ì«»
	virtual int rettuf() const;
	virtual int retpaid() const;
	virtual std::vector<nodesub> retsubm(int mon) const;
	virtual void editor(std::string newth, editF kind);
	virtual void paidf(int p);
	virtual const std::vector<bool> getpresent(int month) const;
	virtual std::vector<bool> retgetallsal() const;
	virtual void accept(reception& vis, consolI& ci) = 0;
	virtual ~person() = default;
};
