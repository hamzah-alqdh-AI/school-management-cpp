#include "report.h"
#include <filesystem>
#include <fstream>
#include "backdoor/cleanline.h"
#include <iostream>
std::string report::retsub(int ns)
{
	if (ns == 0)
		return "quraan";
	if (ns == 1)
		return "islamic";
	if (ns == 2)
		return "history";
	if (ns == 3)
		return "math";
	if (ns == 4)
		return "physic";
	return "";
}
void report::makeonet(std::string link, std::string id)
{
	std::unique_ptr<cleanline> cl = std::make_unique<cleanline>();
	std::ofstream out("Rreports/teatcher/temp.txt", std::ios::app);
	std::ifstream in(link + "data.txt");
	std::string line = "";
	out << id << '/';
	int c = 0;
	while (std::getline(in, line))
	{
		if (c == 1)
			out << line << " : ";
		c++;
	}
	in.close();
	for (int i = 1; i < 4; i++)
	{
		std::ifstream month(link + "months/month" + std::to_string(i) + ".txt");
		line = "";
		int absent = 0;
		c = 0;
		std::string salap;
		std::string token;
		while (std::getline(month, line))
		{
			if (c < 30)
			{
				if (cl->clean(line) == "0")
					absent++;
			}
			if (c == 31)
				salap = cl->clean(line);
			if (c == 32)
				token = cl->clean(line);
			c++;
		}
		out << "   month" << i << "(absent : " << absent << " / salary : " << salap << '_' << token << ')' << '\n';
	}
	out.close();
}
void report::maketeatcher()
{
	std::filesystem::create_directories("Rreports/teatcher");
	std::ifstream in("data/teatcher/IDS.txt");
	if (!in)
		return;
	std::string line = "";
	std::unique_ptr<cleanline> cl = std::make_unique<cleanline>();
	while (std::getline(in, line))
	{
		line = cl->clean(line);
		std::string link = "data/teatcher/" + line + '/';
		makeonet(link, line);
	}
	in.close();
	std::filesystem::remove("Rreports/teatcher/report.txt");
	std::filesystem::rename("Rreports/teatcher/temp.txt", "Rreports/teatcher/report.txt");
}
void report::makeones(std::string link, std::string id, int clas)
{
	std::unique_ptr<cleanline> cl = std::make_unique<cleanline>();
	std::ifstream in(link + "/data.txt");
	if (!in)
		return;
	std::ofstream out("Rreports/student/" + std::to_string(clas) + "/temp.txt", std::ios::app);
	out << id << '/';
	int c = 0;
	std::string line = "";
	while (std::getline(in, line))
	{
		if (c == 1)
			out << cl->clean(line) << " : ";
		c++;
	}
	in.close();
	for (int i = 1; i < 4; i++)
	{
		std::string month = link + "/months/month" + std::to_string(i) + '/';
		std::ifstream absent(month + "present.txt");
		if (!absent)
			return;
		std::string abs = "";
		int ca = 0;
		while (std::getline(absent, abs))
		{
			if (cl->clean(abs) == "0")
				ca++;
		}
		absent.close();
		out << "month " << i << ": " << "<absent " << ca << '>' << " {";
		int m;
		if (clas <= 6)
			m = 3;
		else
			m = 5;
		for (int j = 0; j < m; j++)
		{
			std::string subject = retsub(j);
			out << subject << "(";
			std::ifstream sub(month + subject + ".txt");
			if (!sub)
				return;
			std::string grade = "";
			while (std::getline(sub, grade))
			{
				out << grade << " ,";
			}
			out << ") - ";
		}
		out << "}\n";
	}
}
void report::makeoneclass(int clas)
{
	std::string link = "data/student/" + std::to_string(clas);
	std::filesystem::create_directories("Rreports/student/" + std::to_string(clas));
	std::ifstream in(link + "/IDS.txt");
	std::filesystem::create_directories(link);
	if (!in)
	{
		return;
	}
	std::string line = "";
	std::unique_ptr<cleanline> cl = std::make_unique<cleanline>();
	while (std::getline(in, line))
	{
		line = cl->clean(line);
		std::string link0 = link + '/' + line + '/';
		makeones(link + '/' + cl->clean(line), line, clas);
	}
	in.close();
}
void report::makestudent()
{
	for (int i = 1; i <= 12; i++)
	{
		makeoneclass(i);
		std::ifstream sure("Rreports/student/" + std::to_string(i) + "/temp.txt");
		bool s = false;
		if (sure)
			s = true;
		sure.close();
		if (s)
		{
			std::filesystem::remove("Rreports/student/" + std::to_string(i) + "/report.txt");
			std::filesystem::rename("Rreports/student/" + std::to_string(i) + "/temp.txt", "Rreports/student/" + std::to_string(i) + "/report.txt");
		}
	}
}
void report::makerep()
{
	maketeatcher();
	makestudent();
}