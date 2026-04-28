#pragma once
#include <memory>
#include "alltypesf/alltypes.h"
#include "service/service.h"
class request_data
{
	std::unique_ptr<service> ser;
	data_bag db;
	data_bag_rec dbr;
	kindDegree change(int k);
	void test(service& serr, storage& s, int ii, int jj);
public:
	void disition();
};