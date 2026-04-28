#include "deletestorage.h"
#include "typesave.h"
#include <filesystem>
#include <string>
#include <fstream>
#include <iostream>
void deletestorage::delet(delfile df)
{
	if (df.kp == serper::teatcher)
		std::filesystem::remove_all("data/teatcher/" + std::to_string(df.id));
	else
		std::filesystem::remove_all("data/student/" + std::to_string(df.clas) + '/' + std::to_string(df.id));
	std::ifstream in("data/IDS.txt");
	std::ofstream out("data/tids.txt");
	std::string line = "";
	while (std::getline(in, line))
	{
		if (std::stoi(line.substr(2)) != df.id)
			out << line << '\n';
	}
	in.close();
	out.close();
	std::filesystem::remove("data/IDS.txt");
	std::filesystem::rename("data/tids.txt", "data/IDS.txt");
	std::string link;
	std::string linkt;
	if(df.kp == serper::teatcher)
	{
		link = "data/teatcher/IDS.txt";
		linkt = "data/teatcher/temp.txt";
	}
	else
	{
		link = "data/student/" + std::to_string(df.clas) + "/IDS.txt";
		linkt = "data/student/" + std::to_string(df.clas) + "/temp.txt";
	}
	std::ifstream inn(link);
	std::ofstream outt(linkt);
	if (!inn)
		return;
	std::string linee = "";
	while (std::getline(inn, linee))
	{
		if (df.id != std::stoi(linee))
			outt << linee << '\n';
	}
	inn.close();
	outt.close();
	std::filesystem::remove(link);
	std::filesystem::rename(linkt, link);
}