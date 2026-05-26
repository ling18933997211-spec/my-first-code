#include "stdafx.h"
#include "CustomDSSever.h"
#include "GameFunction.h"

//////////////////////////////////////////////////////////////////////////
//CustomDSSever.cpp和CustomDSSever.h是DataServer.exe程序的开发者功能,生成的MuDeveloperMode.dll放入DataServer文件夹会读取
//DataServer.exe程序的开发者功能和其他的程序的开发者功能不相关,整合一起是方便更新,有兴趣的可以自己拆开单独创建一个工程
//////////////////////////////////////////////////////////////////////////

pLogAdd		LogAdd_DS = NULL;
pLogAddC	LogAddC_DS = NULL;
pLogAddTD	LogAddTD_DS = NULL;
pCustomMainDSDataSend	CustomMainDSDataSend = NULL;

//获取DS内部的一些函数和数据,启动的时候会执行一次
MUDEVELOPERMODE_API void DataGet_DS(DWORD *Data,int Cnt,HWND hWnd)		
{
#ifdef DEBUGMODE
	InitConsole();
#endif
	int GetCnt = 0;
	LogAdd_DS = (pLogAdd)Data[GetCnt];							GetCnt++;
	LogAddC_DS = (pLogAddC)Data[GetCnt];						GetCnt++;
	LogAddTD_DS = (pLogAddTD)Data[GetCnt];						GetCnt++;
	CustomMainDSDataSend = (pCustomMainDSDataSend)Data[GetCnt];	GetCnt++;


	//相关数据库初始化放到这里


	LogAddC_DS(2,"[开发者] 初始化获得DS数据");
}
//接受GS发送过来的0XDF封包数据 
MUDEVELOPERMODE_API void GSServerReciveData(BYTE *ReceiveBuffer, int aIndex)
{
	int subcode;
	if( ReceiveBuffer[0] == 0xC1 )	//0xC1 协议
	{
		LPPBMSG_HEAD2 Data = (LPPBMSG_HEAD2)ReceiveBuffer;
		subcode = Data->subcode;
	}
	else if( ReceiveBuffer[0] == 0xC2 )	//0xC2 协议
	{
		LPPWMSG_HEAD2 Data = (LPPWMSG_HEAD2)ReceiveBuffer;
		subcode = Data->subcode;
	}
	//封包处理
	switch(subcode)
	{
	case 0x0:
		{
			PMSG_DS_TEST_RESULT  * lpMsg = (PMSG_DS_TEST_RESULT *)ReceiveBuffer;
//#ifdef DEBUGMODE
			printf("[开发者] 接受 GS 发送的0xC1封包 数据 [%d-%d-%d-%d]\n",lpMsg->Data[0],lpMsg->Data[1],lpMsg->Data[2],lpMsg->Data[3]);
//#endif //
			if (CustomMainDSDataSend)
			{
				CustomMainDSDataSend(aIndex, ReceiveBuffer,lpMsg->h.size);//发送回去给GS
			}
		}
		
		break;
	case 0x1:
		{
			PWMSG_DS_TEST_RESULT  * lpMsg = (PWMSG_DS_TEST_RESULT *)ReceiveBuffer;
//#ifdef DEBUGMODE
			printf("[开发者] 接受 GS 发送的0xC2封包 数据 [%d-%d-%d-%d][%d]\n",lpMsg->Data[0],lpMsg->Data[1],lpMsg->Data[2],lpMsg->Data[3],MAKE_NUMBERW(lpMsg->h.sizeH,lpMsg->h.sizeL));
//#endif //
			if (CustomMainDSDataSend)
			{
				CustomMainDSDataSend(aIndex, ReceiveBuffer,MAKE_NUMBERW(lpMsg->h.sizeH,lpMsg->h.sizeL));//发送回去给GS
			}
		}	
		break;
	};
}