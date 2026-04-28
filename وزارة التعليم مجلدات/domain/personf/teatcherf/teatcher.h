#pragma once
#include "personf/person.h"
class teatcher : public person
{
	int salary;
	std::vector<bool> forsal;
public:
	teatcher(int i, std::string n, int a, int s);
	void editor(std::string newth, editF kind) override;
	serper retkind() const override;
	bool retgetsal(int month) const override;
	void addDegreeORsalary(vardegandsal x) override;
	float retsalaryafterpresent(int month) const override; // œ«·…  Õ”» «·—« » »⁄œ Œ’„ «Ì«„ «·€Ì«»
	int retsalary() const override;
	std::vector<bool> retgetallsal() const override;
	void accept(reception& vis, consolI& ci) override;
};
