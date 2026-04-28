#pragma once
#include "storage.h"
class filestorage : public storage
{
	std::string retsub(nodesub ns);
public:
	void save(const data_person& dp) override;
};