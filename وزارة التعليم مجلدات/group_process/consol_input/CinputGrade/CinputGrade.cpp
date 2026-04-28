#include <iostream>
#include "CinputGrade.h"
using namespace std;
dataEmer CinputGrade::cinn(datarec dr)
{
	/*åä ÇáãİÊÑÖ Çä äĞßÑ ÇÓã ßá ãÇÏÉ ÚäÏ ÇÏÎÇá ÇáÏÑÌÉ
	æÇä äÍÏÏ ÇáÇÏÎÇá ÈãÇíÊäÇÓÈ ãÚ ÇáÏÑÌÉ ..Ôİåí 20 ÊÍÑíÑí 60
	áßä ÇáßæÏ ÓíØæá ÈÏæä İÇÆÏÉ ÊÚáíãíÉ*/
	dataEmer de;
	de.degree = dr.degree;
	cout << "ENter grade of : " << dr.id << endl;
	for (int i = 0; i < de.degree.size(); i++)
	{
		cin >> de.degree[i];
	}
	return de;
}