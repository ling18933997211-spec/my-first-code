#include "stdafx.h"
#include "CustomAHSever.h"
#include "GameFunction.h"

//////////////////////////////////////////////////////////////////////////
//CustomAHSever.cpp和CustomAHSever.h是AuctionHouseServer.exe程序的开发者功能,生成的MuDeveloperMode.dll放入AuctionHouseServer文件夹会读取
//AuctionHouseServer.exe程序的开发者功能和其他的程序的开发者功能不相关,整合一起是方便更新,有兴趣的可以自己拆开单独创建一个工程
//////////////////////////////////////////////////////////////////////////
pLogAdd		LogAdd_AH = NULL;
pLogAddC	LogAddC_AH = NULL;
pLogAddTD	LogAddTD_AH = NULL;
int			AHSettlementType = -1;//结算种类 0积分1元宝4现金
//获取AH内部的一些函数和数据,启动的时候会执行一次
MUDEVELOPERMODE_API void DataGet_AH(DWORD *Data,int Cnt,HWND hWnd)		
{
#ifdef DEBUGMODE
	InitConsole();
#endif
	int GetCnt = 0;
	LogAdd_AH = (pLogAdd)Data[GetCnt];							GetCnt++;
	LogAddC_AH = (pLogAddC)Data[GetCnt];						GetCnt++;
	LogAddTD_AH = (pLogAddTD)Data[GetCnt];						GetCnt++;
	AHSettlementType = Data[GetCnt];							GetCnt++;


	LogAddC_AH(2,"[开发者] 初始化获得AH数据,结算种类 %d",AHSettlementType);
}
//ItemData是16位BYTE的物品数据,和背包仓库中存放在数据库内是一样的,请自己解析
MUDEVELOPERMODE_API void ItemBuy_AH(char *AccountID,char *Name,int Value,int Tax,
									const char *SettlementType,char *SellName,const char *ItemName,int PeriodIndex,BYTE *ItemData)		
{
#ifdef DEBUGMODE
	printf("[开发者] [%s][%s] 花费(价格%d,税金%d)(%s) 购买玩家[%s]销售物品[%s]数据库编号[%d]\n",
		AccountID,Name,Value,Tax,SettlementType,SellName,ItemName,PeriodIndex);
#endif
}
//ItemData是16位BYTE的物品数据,和背包仓库中存放在数据库内是一样的,请自己解析
MUDEVELOPERMODE_API void ItemUpOn_AH(char *AccountID,char *Name,int Value,int Type,
									int MoneyValue,char *ItemName,int Level,int PeriodIndex,BYTE *ItemData)		
{
#ifdef DEBUGMODE
	if (Type ==1)//金币
	{
		printf("[开发者][%s][%s] 数据库编号[%d] 金币[%d]万 售价[%d]\n",AccountID,Name,PeriodIndex,MoneyValue,Value);
	}
	else
	{
		printf("[开发者]%s][%s] 数据库编号[%d] 物品名称[%s]等级[%d] 售价[%d]\n",AccountID,Name,PeriodIndex,ItemName,Level,Value);
	}
	
#endif
}