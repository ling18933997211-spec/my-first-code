#include "stdafx.h"
#include <io.h>
#include <fcntl.h>
#include "GameServer.h"
#include "GameFunction.h"
#include "UIDefine.h"

pLogAdd		LogAdd = NULL;
pLogAddC	LogAddC = NULL;
pLogAddTD	LogAddTD = NULL;

pGCServerMsgAllType	GCServerMsgAllType =NULL;

pCurrencyCompare CurrencyCompare = NULL;
pCurrencyGet CurrencyGet = NULL;
pCurrencyAdd CurrencyAdd = NULL;
pCurrencySub CurrencySub = NULL;

pgObjMoveGate gObjMoveGate = NULL;

pIsSafeZone IsSafeZone = NULL;

pItemSerialCreateSend ItemSerialCreateSend =NULL;

pgObjInventoryDeleteItem gObjInventoryDeleteItem =NULL;
pGCInventoryItemDeleteSend GCInventoryItemDeleteSend =NULL;
pCustomChatTargetSend CustomChatTargetSend =NULL;//21-03-28增加
pSetBFBData SetBFBData = NULL;//21-11-19增加
pGetGensInfo GetGensInfo = NULL;//22-01-21增加
pSetGensInfo SetGensInfo = NULL;//22-01-21增加
pgObjCalCharacter gObjCalCharacter = NULL;//22-03-25增加
pgObjSearchActiveEffectIndex gObjSearchActiveEffectIndex= NULL;//22-04-10增加(LV2使用)
pgObjRemoveBuffEffectIndex gObjRemoveBuffEffectIndex= NULL;//22-04-10增加(LV2使用)

pgObjApplyBuffEffectDurationIndex gObjApplyBuffEffectDurationIndex= NULL;//22-07-28日增加(LV2使用)
pNormalAddEXP NormalAddEXP= NULL;//22-07-28日增加
pMLAddEXP MLAddEXP= NULL;//22-07-28日增加
pCheckIsMLCharacterIndex CheckIsMLCharacterIndex= NULL;//22-07-28日增加
pUserChange UserChange= NULL;//  [4/13/2023 增加]
pCGItemDropRequest CGItemDropRequest= NULL; //  [5/30/2023 增加]

pGCItemDurSend GCItemDurSend= NULL;//  [7/30/2024 增加]
pGetItemItemOverlap GetItemItemOverlap= NULL;//  [7/30/2024 增加]
pGCSendInsertInfo GCSendInsertInfo = NULL;//  [4/6/2025 增加]
pGetVIPLV GetVIPLV = NULL;//  [6/1/2025 增加]
pUpDateVIPLV UpDateVIPLV = NULL;//  [6/1/2025 增加]
pGetItemAttrCopy GetItemAttrCopy = NULL;//  [6/1/2025 增加]
pGCServerHotMsgAllType	GCServerHotMsgAllType =NULL;//  [1/23/2026 增加]

pCustomSetIfState	CustomSetIfState= NULL;// // [3/26/2026 增加]
pCustomGetIfState	CustomGetIfState= NULL;// // [3/26/2026 增加]
pCustomDataSend		CustomDataSend= NULL;// // [3/26/2026 增加]
pCustomNpcDataSend	CustomNpcDataSend= NULL;// // [3/26/2026 增加]
pCustomDSDataSend	CustomDSDataSend= NULL;// // [4/21/2026 增加]
//--------------------------------------------------------------------------------------------------------
//通过帐号序号获得帐号数据结构体
_stCusObject * GetObjectStruct(int aIndex)
{
	if(aIndex >=0 && aIndex< gCusGameServer.m_ObjMax)
	{
		_stCusObject * pCusObject = (_stCusObject *)(gCusGameServer.m_CusObjectAttribute + aIndex*gCusGameServer.m_CusObjectSize);
		pCusObject->pInventory = (CItem *)(*(DWORD *)pCusObject->pInventoryAddress);//背包地址要实时获取
		return pCusObject;
	}
	return NULL;
}
//通过帐号序号获得自定义的帐号数据结构体
_stCusObjectAdd * GetObjectStrucAdd(int aIndex)
{
	if(aIndex >=0 && aIndex< gCusGameServer.m_ObjMax)
	{
		if(CusObjectAdd)
		{
			return &CusObjectAdd[aIndex];
		}
	}
	return NULL;
}
//通过帐号序号检测玩家是否在线
BOOL gObjIsConnected(int aIndex)
{
	if ( aIndex < 0 || aIndex > gCusGameServer.m_ObjMax-1)
	{
		return FALSE;
	}
	_stCusObject *pCusObject = GetObjectStruct(aIndex);

	if ( *(pCusObject->Connected) < PLAYER_PLAYING )
	{
		return FALSE;
	}
	return TRUE;
}
//增加攻击力,Rate是百分比
void gOjbSetAttackInc(int aIndex,int Rate)
{
	_stCusObject *pCusObject = GetObjectStruct(aIndex);
	if(pCusObject)
	{
		*pCusObject->m_AttackDamageMinLeft	+= (*pCusObject->m_AttackDamageMinLeft*Rate)/100;
		*pCusObject->m_AttackDamageMaxLeft	+= (*pCusObject->m_AttackDamageMaxLeft*Rate)/100;
		*pCusObject->m_AttackDamageMinRight	+= (*pCusObject->m_AttackDamageMinRight*Rate)/100;
		*pCusObject->m_AttackDamageMaxRight	+= (*pCusObject->m_AttackDamageMaxRight*Rate)/100;
		*pCusObject->m_MagicDamageMin			+= (*pCusObject->m_MagicDamageMin*Rate)/100;
		*pCusObject->m_MagicDamageMax			+= (*pCusObject->m_MagicDamageMax*Rate)/100;
			
		if(*pCusObject->Class == CLASS_SUMMONER)//召唤
		{
			*pCusObject->m_iSummonerBookSpellDamageMin += (*pCusObject->m_iSummonerBookSpellDamageMin*Rate)/100;
			*pCusObject->m_iSummonerBookSpellDamageMax += (*pCusObject->m_iSummonerBookSpellDamageMax*Rate)/100;
		}
	}
}
//减少攻击力,Rate是百分比
void gOjbSetAttackDec(int aIndex,int Rate)
{
	_stCusObject *pCusObject = GetObjectStruct(aIndex);
	if(pCusObject)
	{
		*pCusObject->m_AttackDamageMinLeft	-= (*pCusObject->m_AttackDamageMinLeft*Rate)/100;
		*pCusObject->m_AttackDamageMaxLeft	-= (*pCusObject->m_AttackDamageMaxLeft*Rate)/100;
		*pCusObject->m_AttackDamageMinRight	-= (*pCusObject->m_AttackDamageMinRight*Rate)/100;
		*pCusObject->m_AttackDamageMaxRight	-= (*pCusObject->m_AttackDamageMaxRight*Rate)/100;
		*pCusObject->m_MagicDamageMin			-= (*pCusObject->m_MagicDamageMin*Rate)/100;
		*pCusObject->m_MagicDamageMax			-= (*pCusObject->m_MagicDamageMax*Rate)/100;
			
		if(*pCusObject->Class == CLASS_SUMMONER)//召唤
		{
			*pCusObject->m_iSummonerBookSpellDamageMin -= (*pCusObject->m_iSummonerBookSpellDamageMin*Rate)/100;
			*pCusObject->m_iSummonerBookSpellDamageMax -= (*pCusObject->m_iSummonerBookSpellDamageMax*Rate)/100;
		}
	}
}
//初始化CMD窗口,用于显示调试信息
void InitConsole()
{
	AllocConsole();
	HANDLE handle_out = GetStdHandle(STD_OUTPUT_HANDLE);
	int hCrt = _open_osfhandle((long) handle_out, _O_TEXT);
	FILE* hf_out = _fdopen(hCrt, "w");
	setvbuf(hf_out, NULL, _IONBF, 1);
	*stdout = *hf_out;

	HANDLE handle_in = GetStdHandle(STD_INPUT_HANDLE);
	int hCrtin = _open_osfhandle((long) handle_in, _O_TEXT);
	FILE* hf_in = _fdopen(hCrtin, "r");
	setvbuf(hf_in, NULL, _IONBF, 1);
	*stdin = *hf_in;
}
void MsgBox(char *szlog, ...)
{
	char szBuffer[512]="";
	va_list pArguments;
	va_start(pArguments, szlog);
	vsprintf(szBuffer, szlog, pArguments);
	va_end(pArguments);
	MessageBox(NULL, szBuffer, "error", MB_OK|MB_APPLMODAL);
}
//用于分隔字符串中空格和制表符
//比如
//SplitStr("/移动地图 123 111",char* out,0) ->out结果就是 /移动地图
//SplitStr("/移动地图 123 111",char* out,1) ->out结果就是 123
//SplitStr("/移动地图 123 111",char* out,2) ->out结果就是 111
void SplitStr(char* arg,char* out,int pos)
{
	int count=0,p=0;

	int len = strlen(arg);

	for(int s=0;s < len;s++)
	{
		if(arg[s] == 0x20||arg[s] == 0x9)//空格和制表符
		{
			if((len > s+1) && arg[s+1] !=0x20 && arg[s+1] != 0x9)//连续的空格和制表符不行
			{
				count++;
			}
		}
		else if(count == pos)
		{
			out[p] = arg[s];
			p++;
		}
	}   
}