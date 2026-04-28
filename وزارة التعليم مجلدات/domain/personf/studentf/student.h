#pragma once
#include "personf/person.h"
#include "alltypesf/alltypes.h"
class month;
class student : public person
{
	int clas;
	int tuf; // —”Ê„ œ—«”Ì…
	int paid; // «·—”Ê„ «·„œ›Ê⁄…
	std::vector<std::unique_ptr<month>> m;
public:
	student(int i, std::string n, int a, int c);
	void editor(std::string newth, editF kind) override;
	serper retkind() const override;
	void addDegreeORsalary(vardegandsal x) override;
	void paidf(int p) override;
	int retclass() const override;
	void accept(reception& vis, consolI& ci) override;
	int retsizemonth() const;
	std::vector<nodesub> retsubm(int mon) const override;
	int rettotal(int mon) const;
	float retavrage(int mon) const;
	int rettuf() const override;
	int retpaid() const override;
};