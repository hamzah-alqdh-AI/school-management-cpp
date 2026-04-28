#include "tostruct.h"
#include "personf/person.h"
#include "personf/studentf/student.h"
#include "personf/teatcherf/teatcher.h"
#include "alltypesf/global.h"
#include "backdoor/cleanline.h"
#include <fstream>
#include <iostream>
int tostruct::retclass(char c)
{
	if (c == 'a')
		return 10;
	if (c == 'b')
		return 11;
	if (c == 'c')
		return 12;
	return c - '0';
}
nodesub tostruct::gradesub(std::string link, subject sub)
{
	nodesub ns;
	ns.sub = sub;
	std::ifstream file(link);
	if (!file)
		return ns;
	std::string line = "";
	int c = 0;
	while (std::getline(file, line))
	{
		if (c == 0)
			ns.valueP = std::stoi(line);
		else if (c == 1)
			ns.valueH = std::stoi(line);
		else if (c == 2)
			ns.valueSH = std::stoi(line);
		c++;
	}
	return ns;
}
data_person tostruct::teatcherr(std::string id)
{
	data_person dpt;
	id.erase(0, 2);
	dpt.kp = serper::teatcher;
	std::ifstream filet("data/teatcher/" + id + "/data.txt");
	if (!filet)
		return dpt;
	dpt.id = std::stoi(id);
	std::string line;
	int c = 0;
	while (std::getline(filet, line))
	{
		if (c == 1)
			dpt.name = line;
		if (c == 2)
			dpt.salary = std::stoi(line);
		if (c == 3)
			dpt.age = std::stoi(line);
		c++;
	}
	filet.close();
	dpt.forsal.resize(config::months);
	dpt.forpres.resize(config::months);
	for (int i = 0; i < config::months; i++)
	{
		std::string linkm = "data/teatcher/" + id + "/months/month" + std::to_string(i + 1) + ".txt";
		std::ifstream filem(linkm);
		if (!filem)
			return dpt;
		std::string line;
		int c = 0;
		dpt.forpres[i].forpresday.resize(30);
		while (std::getline(filem, line))
		{
			std::unique_ptr<cleanline> cl = std::make_unique<cleanline>();
			line = cl->clean(line);
			if (line == "0" && c < 30)
				dpt.forpres[i].forpresday[c] = false;
			else if (line == "1" && c < 30)
				dpt.forpres[i].forpresday[c] = true;
			else if (line == "yes")
				dpt.forsal[i] = true;
			c++;
			if (c == 33)
				c = 0;
		}
		filem.close();
	}
	return dpt;
}
data_person tostruct::studentt(std::string id)
{
	data_person dps;
	dps.kp = serper::student;
	dps.clas = retclass(id[1]);
	id.erase(0, 2);
	std::ifstream files("data/student/" + std::to_string(dps.clas) + '/' + id + "/data.txt");
	if (!files)
		return dps;
	dps.id = std::stoi(id);
	int c = 0;
	std::string line;
	while (std::getline(files, line))
	{
		if (c == 1)
			dps.name = line;
		if (c == 2)
			dps.clas = std::stoi(line);
		if (c == 3)
			dps.age = std::stoi(line);
		if (c == 4)
			dps.tuf = std::stoi(line);
		if (c == 5)
			dps.paid = std::stoi(line);
		c++;
	}
	files.close();
	std::string link0 = "data/student/" + std::to_string(dps.clas) + '/' + id + "/months/";
	dps.ms.resize(config::months);
	std::string link;
	dps.forpres.resize(config::months);
	for (int j = 0; j < config::months; j++)
	{
		link = link0 + "month" + std::to_string(j+1) + "/";
		if (dps.clas <= 6)
			dps.ms[j].msub.resize(3);
		else
			dps.ms[j].msub.resize(5);
		std::ifstream filep(link + "present.txt");
		if (!filep)
			return dps;
		std::string line;
		int c = 0;
		dps.forpres[j].forpresday.resize(30);
		while (std::getline(filep, line))
		{
			if (line == "0")
				dps.forpres[j].forpresday[c++] = false;
			else if (line == "1")
				dps.forpres[j].forpresday[c++] = true;
		}
		filep.close();
		dps.ms[j].msub[0] = gradesub(link + "quraan.txt", subject::quraan);
		dps.ms[j].msub[1] = gradesub(link + "islamic.txt", subject::islamic);
		dps.ms[j].msub[2] = gradesub(link + "history.txt", subject::history);
		if (dps.clas > 6)
		{
			dps.ms[j].msub[3] = gradesub(link + "math.txt", subject::math);
			dps.ms[j].msub[4] = gradesub(link + "physic.txt", subject::physic);
		}
	}
	return dps;
}
std::vector<std::unique_ptr<person>> tostruct::change()
{
	data_person dp;
	std::vector<std::unique_ptr<person>> p;
	std::ifstream fileid("data/IDS.txt");
	if (!fileid)
		return p;
	std::string id = "";
	while (std::getline(fileid, id))
	{
		if (id[0] == 't')
		{
			dp = teatcherr(id);
			p.push_back(std::make_unique<teatcher>(dp.id, dp.name, dp.age, dp.salary));
			for (int i = 0; i < config::months; i++)
			{
				for (int j = 0; j < 30; j++)
				{
					if (dp.forpres[i].forpresday[j])
						p.back()->addpresentday(i + 1, j + 1);
				}
				if (dp.forsal[i])
				{
					vardegandsal v;
					v.month = i + 1;
					p.back()->addDegreeORsalary(v);
				}
			}
		}
		else if (id[0] == 's')
		{
			dp = studentt(id);
			p.push_back(std::make_unique<student>(dp.id, dp.name, dp.age, dp.clas));
			p.back()->paidf(dp.paid);
			for (int i = 0; i < config::months; i++)
			{
				for (int j = 0; j < 30; j++)
				{
					if (dp.forpres[i].forpresday[j])
						p.back()->addpresentday(i + 1, j + 1);
				}
				grades g;
				g.p.resize(dp.ms[i].msub.size());
				g.h.resize(dp.ms[i].msub.size());
				g.sh.resize(dp.ms[i].msub.size());
				for (int j = 0; j < dp.ms[i].msub.size(); j++)
				{
					g.p[j] = dp.ms[i].msub[j].valueP;
					g.h[j] = dp.ms[i].msub[j].valueH;
					g.sh[j] = dp.ms[i].msub[j].valueSH;
				}
				vardegandsal v;
				v.clas = dp.clas;
				v.month = i + 1;
				v.degree = g.p;
				v.kd = kindDegree::paper;
				p.back()->addDegreeORsalary(v);
				v.degree = g.h;
				v.kd = kindDegree::homeW;
				p.back()->addDegreeORsalary(v);
				v.degree = g.sh;
				v.kd = kindDegree::oral;
				p.back()->addDegreeORsalary(v);
			}
		}
		std::cout << p.back()->retname() << " : " << p.back()->retid() << '\n';
	}
	return p;
}