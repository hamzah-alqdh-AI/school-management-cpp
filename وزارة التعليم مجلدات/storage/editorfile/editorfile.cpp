#include "editorfile.h"
#include "typesave.h"
#include <fstream>
#include <filesystem>
#include <string>
#include "backdoor/cleanline.h"
#include <iostream>
std::string editor::namesub(int i)
{
	if (i == 0)
		return "quraan.txt";
	else if (i == 1)
		return "islamic.txt";
	else if (i == 2)
		return "history.txt";
	else if (i == 3)
		return "math.txt";
	else if (i == 4)
		return "physic.txt";
	return "";
}
int editor::lineedit(kindDegree kd)
{
	if (kd == kindDegree::paper)
		return 1;
	else if (kd == kindDegree::homeW)
		return 2;
	else if (kd == kindDegree::oral)
		return 3;
	return 0;
}
void editor::present(data_editor de)
{
	std::string link = "";
	std::string linkt = "";
	if (de.kp == serper::teatcher)
	{
		link = "data/teatcher/" + std::to_string(de.id) + "/months/";
		linkt = link + "temp.txt";
		link = link + "month" + std::to_string(de.month) + ".txt";
	}
	else
	{
		link = "data/student/" + std::to_string(de.clas) + '/' + std::to_string(de.id) + "/months/month" + std::to_string(de.month) + '/';
		linkt = link + "temp.txt";
		link = link + "present.txt";
	}
	std::ifstream in(link);
	std::ofstream out(linkt);
	if (!in)
	{
		return;
	}
	std::string line = "";
	int c = 1;
	while (std::getline(in, line))
	{
		if (c == de.day)
			out << 1 << '\n';
		else if (c == 32)
		{
			out << de.salap << '\n';
		}
		else
			out << line << '\n';
		c++;
	}
	in.close();
	out.close();
	std::filesystem::remove(link);
	std::filesystem::rename(linkt, link);
}
void editor::salary(data_editor de)
{
	std::ifstream in("data/teatcher/" + std::to_string(de.id) + "/months/month" + std::to_string(de.month) + ".txt");
	std::ofstream out("data/teatcher/" + std::to_string(de.id) + "/months/temp.txt");
	if (!in)
		return;
	std::string line = "";
	cleanline cl;
	while (std::getline(in, line))
	{
		line = cl.clean(line);
		if (line == "no")
			out << "yes\n";
		else
			out << line << '\n';
	}
	in.close();
	out.close();
	std::filesystem::remove("data/teatcher/" + std::to_string(de.id) + "/months/month" + std::to_string(de.month) + ".txt");
	std::filesystem::rename("data/teatcher/" + std::to_string(de.id) + "/months/temp.txt", "data/teatcher/" + std::to_string(de.id) + "/months/month" + std::to_string(de.month) + ".txt");
}
void editor::nascp(data_editor de)
{
	std::string link = "";
	if (de.kp == serper::teatcher)
		link = "data/teatcher/" + std::to_string(de.id) + '/';
	else
		link = "data/student/" + std::to_string(de.clas) + '/' + std::to_string(de.id) + '/';
	std::ifstream in(link + "data.txt");
	std::ofstream out(link + "temp.txt");
	std::string line = "";
	int c = 1;
	if (!in)
		return;
	while (std::getline(in, line))
	{
		if (de.ef == editF::name && c == 2)
			out << de.newthing << '\n';
		else if (de.ef == editF::salary && c == 3)
			out << de.newthing << '\n';
		else if (de.ef == editF::clas && c == 3)
			out << de.newthing << '\n';
		else if (de.ef == editF::age && c == 4)
			out << de.newthing << '\n';
		else if (de.ef == editF::paid && c == 6)
			out << de.newthing << '\n';
		else
			out << line << '\n';
		c++;
	}
	in.close();
	out.close();
	std::filesystem::remove(link + "data.txt");
	std::filesystem::rename(link + "temp.txt", link + "data.txt");
	if (de.ef == editF::clas)
	{
		std::string old = "data/student/" + std::to_string(de.clas) + '/' + std::to_string(de.id);
		std::string neww = "data/student/" + de.newthing + '/' + std::to_string(de.id);
		std::filesystem::create_directories("data/student/" + de.newthing);
		if (std::filesystem::exists(neww))
		{
			std::filesystem::remove_all(old);
			return;
		}
		std::filesystem::rename(old, neww);
	}
}
void editor::grade(data_editor de)
{
	std::string link = "data/student/" + std::to_string(de.clas) + '/' + std::to_string(de.id) + "/months/month" + std::to_string(de.vd.month) +'/';
	int linee = lineedit(de.vd.kd);
	for (int i = 0; i < de.vd.degree.size(); i++)
	{
		std::ifstream in(link + namesub(i));
		std::ofstream out(link + "temp.txt");
		if (!in)
			return;
		std::string line = "";
		int c = 1;
		while (std::getline(in, line))
		{
			if (c == linee)
				out << de.vd.degree[i] << '\n';
			else
				out << line << '\n';
			c++;
		}
		in.close();
		out.close();
		std::filesystem::remove(link + namesub(i));
		std::filesystem::rename(link + "temp.txt", link + namesub(i));
	}
}
void editor::edit(data_editor de)
{
	if (de.ef == editF::presentday)
		present(de);
	else if (de.ef == editF::getsalary)
		salary(de);
	else if(de.ef == editF::addgrade1)
		grade(de);
	else
	{
		nascp(de);
	}
}