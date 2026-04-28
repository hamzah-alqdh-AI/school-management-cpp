#include "filestorage/filestorage.h"
#include <filesystem>
#include <fstream>
#include <string.h>
#include <iostream>
std::string filestorage::retsub(nodesub ns)
{
	if (ns.sub == subject::history)
		return "history";
	if (ns.sub == subject::islamic)
		return "islamic";
	if (ns.sub == subject::math)
		return "math";
	if (ns.sub == subject::physic)
		return "physic";
	if (ns.sub == subject::quraan)
		return "quraan";
	return "";
}
void filestorage::save(const data_person& dp)
{	
	if (dp.kp == serper::teatcher)
	{
		std::string link = "data/teatcher/";
		link += std::to_string(dp.id);
		std::filesystem::create_directories(link);
	}
	else
	{
		std::string link = "data/student/";
		link += std::to_string(dp.clas) + "/" + std::to_string(dp.id);
		std::filesystem::create_directories(link);
	}
	std::fstream fileid("data/IDS.txt", std::ios::in | std::ios::out | std::ios::app);
	if (!fileid)
	{
		return;
	}
	std::string id = "";
	bool find = false;
	while (std::getline(fileid, id))
	{
		id.erase(0, 2);
		if (id == std::to_string(dp.id))
		{
			find = true;
			break;
		}
	}
	fileid.close();
	if (!find)
	{
		std::ofstream fileid("data/IDS.txt", std::ios::app);
		if (!fileid)
			return;
		if (dp.kp == serper::teatcher)
			fileid << 't' << '0' << dp.id << "\n";
		else
		{
			if (dp.clas < 10)
				fileid << 's' << dp.clas << dp.id << "\n";
			else if (dp.clas == 10)
				fileid << 's' << 'a' << dp.id << "\n";
			else if (dp.clas == 11)
				fileid << 's' << 'b' << dp.id << "\n";
			else if (dp.clas == 12)
				fileid << 's' << 'c' << dp.id << "\n";
		}
		fileid.close();
	}
	if (dp.kp == serper::teatcher)
	{
		std::string link = "data/teatcher/";
		link += std::to_string(dp.id);
		std::string linkfile = link + "/data.txt";
		std::ofstream file(linkfile);
		if (!file)
			return;
		file << dp.id << std::endl << dp.name << std::endl << dp.salary << std::endl << dp.age;
		file.close();
		link += "/months";
		std::filesystem::create_directories(link);
		for (int i = 0; i < dp.forpres.size(); i++)
		{
			std::string numbermonth = "/month";
			numbermonth += std::to_string(i+1);
			numbermonth += ".txt";
			linkfile = link + numbermonth;
			std::ofstream filem(linkfile);
			if (!filem)
				return;
			for (int j = 0; j < dp.forpres[i].forpresday.size(); j++)
			{
				filem << dp.forpres[i].forpresday[j] << "\n";
			}
			filem << "*\n";
			filem << dp.salap[i] << std::endl;
			filem << (dp.forsal[i] ? "yes\n" : "no\n");
			filem.close();
		}
		if(!find)
		{
			std::ofstream fileidt("data/teatcher/IDS.txt", std::ios::app);
			if (!fileidt)
				return;
			fileidt << dp.id << '\n';
			fileidt.close();
		}
	}
	else if (dp.kp == serper::student)
	{
		std::string link = "data/student/";
		link += std::to_string(dp.clas) + "/" + std::to_string(dp.id);
		std::string linkfile = link + "/data.txt";
		std::ofstream file(linkfile);
		if (!file)
			return;
		file << dp.id << "\n" << dp.name << "\n" << dp.clas << "\n" << dp.age << "\n" << dp.tuf << "\n" << dp.paid << "\n";
		file.close();
		link += "/months";
		std::filesystem::create_directories(link);
		for (int i = 0; i < dp.forpres.size(); i++)
		{
			std::string linkfolder = link + "/month" + std::to_string(i + 1) + '/';
			std::filesystem::create_directories(linkfolder);
			for (int j = 0; j < dp.ms[i].msub.size() ; j++)
			{
				std::ofstream filesub(linkfolder + retsub(dp.ms[i].msub[j]) + ".txt");
				if (!filesub)
					return;
				filesub << dp.ms[i].msub[j].valueP << "\n";
				filesub << dp.ms[i].msub[j].valueH << "\n";
				filesub << dp.ms[i].msub[j].valueSH << "\n";
				filesub.close();
			}
			std::ofstream filepres(linkfolder + "present.txt");
			if (!filepres)
				return;
			for (int j = 0; j < dp.forpres[i].forpresday.size(); j++)
			{
				filepres << dp.forpres[i].forpresday[j] << "\n";
			}
			filepres.close();
		}
		if(!find)
		{
			std::ofstream fileids("data/student/" + std::to_string(dp.clas) + "/" + "IDS.txt", std::ios::app);
			if (!fileids)
				return;
			fileids << dp.id << '\n';
			fileids.close();
		}
	}
}