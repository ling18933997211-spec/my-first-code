#include "stdafx.h"
#include "CQuery.h"
#include "SQLConnect.h"

CDBConSQL gSQLConnect;


CDBConSQL::CDBConSQL()
{
}

CDBConSQL::~CDBConSQL()
{

}
BOOL CDBConSQL::Connect()
{
	char szTemp[512]={0};
	BOOL ConnectOK=FALSE;

	char DB_DSN[255]="\0";//DSN
	char DB_DSNNAME[255]="\0";//DSN
	char DB_DSNPASSWORD[255]="\0";//DSN

	GetPrivateProfileStringA("GameserverInfo","DB_DSN","MuOnline",DB_DSN,255,".//DataConfig.ini");//
	GetPrivateProfileStringA("GameserverInfo","DB_DSNNAME","sa",DB_DSNNAME,255,".//DataConfig.ini");//
	GetPrivateProfileStringA("GameserverInfo","DB_DSNPASSWORD","123456",DB_DSNPASSWORD,255,".//DataConfig.ini");//

	if( m_DBQuery.Connect(3, DB_DSN,DB_DSNNAME,DB_DSNPASSWORD) == FALSE )
	{
		MsgBox("DSN %s 连接失败",DB_DSN); 
		ExitProcess(0);
		return FALSE;
	}

	return TRUE;
}
//获得家族点数
int CDBConSQL::GetGensPoint(char *Name)
{
	char GetInfo[100];
	wsprintf(GetInfo, "select %s from Character WHERE Name ='%s'","GenContribution",Name);
	
	if(m_DBQuery.Exec(GetInfo) == FALSE)		return 0;
	
	if(m_DBQuery.Fetch() == SQL_NO_DATA)
	{
		m_DBQuery.Clear();
		return 0;
	}
	
	int GensPoint = m_DBQuery.GetInt("GenContribution");
	
	m_DBQuery.Clear();
	
	if (GensPoint<=0)		return 0;
	return GensPoint;
	
}
//增加家族点数
void CDBConSQL::AddGensPoint(char *Name,int Point)
{
	char PointsIncrease[250];
	wsprintf(PointsIncrease, "UPDATE Character  SET %s = %s+%d WHERE Name = '%s'","GenContribution","GenContribution",Point,Name);
	
	if(m_DBQuery.Exec(PointsIncrease) == FALSE)		return ;

	m_DBQuery.Clear();
}
