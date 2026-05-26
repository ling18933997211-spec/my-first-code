#include "stdafx.h"
#include "CustomJoinSever.h"
#include "GameFunction.h"

//////////////////////////////////////////////////////////////////////////
//CustomJoinSever.cpp和CustomJoinSever.h是JoinServer.exe程序的开发者功能,生成的MuDeveloperMode.dll放入Jonserver文件夹会读取
//JoinServer.exe程序的开发者功能和其他的程序的开发者功能不相关,整合一起是方便更新,有兴趣的可以自己拆开单独创建一个工程
//////////////////////////////////////////////////////////////////////////
pDelUser_JS	DelUser_JS = NULL;	
pLogAdd		LogAdd_JS = NULL;
pLogAddC	LogAddC_JS = NULL;
pLogAddTD	LogAddTD_JS = NULL;
pGJPostNoticeSend	GJPostNoticeSend = NULL;

//获取JS内部的一些函数和数据,启动的时候会执行一次
MUDEVELOPERMODE_API void DataGet_JS(DWORD *Data,int Cnt,HWND hWnd)		
{
#ifdef DEBUGMODE
	InitConsole();
#endif
	int GetCnt = 0;
	LogAdd_JS = (pLogAdd)Data[GetCnt];							GetCnt++;
	LogAddC_JS = (pLogAddC)Data[GetCnt];						GetCnt++;
	LogAddTD_JS = (pLogAddTD)Data[GetCnt];						GetCnt++;
	DelUser_JS = (pDelUser_JS)Data[GetCnt];						GetCnt++;
	GJPostNoticeSend = (pGJPostNoticeSend)Data[GetCnt];			GetCnt++;

	LogAddC_JS(2,"[开发者] 初始化获得JS数据");
}
MUDEVELOPERMODE_API void LoginIn_JS(char *szAccountID ,int ServerCode,char *IP)		
{
#ifdef DEBUGMODE
	printf("[开发者] 玩家 %s 登录游戏,ServerCode %d,IP %s\n",szAccountID,ServerCode,IP);

	PMSG_POSTNOTICE	pMsg = {0};
	pMsg.h.set((LPBYTE)&pMsg,0xA3, sizeof(pMsg));
	pMsg.Type = 1;
	sprintf(pMsg.Notice,"[开发者测试]帐号 %s 登录了游戏",szAccountID);
	memcpy(pMsg.AccountID, szAccountID, 10);
	GJPostNoticeSend(-1,&pMsg);
	/*
	if (strstr(szAccountID,"test00"))
	{
		DelUser_JS("test11");
	}
	*/
#endif
}
MUDEVELOPERMODE_API void LoginOut_JS(char *szAccountID ,int ServerCode)		
{
#ifdef DEBUGMODE
	printf("[开发者] 玩家 %s 登出游戏,ServerCode %d\n",szAccountID,ServerCode);
#endif
}