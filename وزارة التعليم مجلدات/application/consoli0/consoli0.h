#pragma once
struct data_bag;
struct data_bag_rec;
class consoli0
{
public:
	virtual data_bag mainI(data_bag_rec dbr) = 0;
	virtual ~consoli0() = default;
};