#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CQuery.h"
#include<map>



class CDBConSQL  
{
public:
	CQuery m_DBQuery;

public:
	CDBConSQL();
	virtual ~CDBConSQL();

	BOOL Connect();
	int GetGensPoint(char *Name);
	void AddGensPoint(char *Name,int Point);
};

extern CDBConSQL gSQLConnect;