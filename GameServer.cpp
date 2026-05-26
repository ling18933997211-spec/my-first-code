// MuDeveloperMode.cpp : 定义 DLL 应用程序的导出函数。
//

#include "stdafx.h"
#include "GameServer.h"
#include "CustomJobBalance.h"//如果要使用此功能必须要头文件放到这个CPP里,不然找不到对象
#include "UIDefine.h"
#include "CustomDSSever.h"

_stCusGame gCusGameServer;//GS的传递过来的数据
_stCusObjectAdd *CusObjectAdd =NULL;//自定义帐号数据库结构体
GameData gGameData;//整体配置文档

//获得GS内的一些数据-GS启动时调用一次
MUDEVELOPERMODE_API void GameDataGet(DWORD *Data,int Cnt)		
{
	int GetCnt = 0;
	gCusGameServer.m_ObjMax = Data[GetCnt];						GetCnt++;
	gCusGameServer.m_ObjMaxUser = Data[GetCnt];					GetCnt++;
	gCusGameServer.m_ObjMaxMonster = Data[GetCnt];				GetCnt++;
	gCusGameServer.m_ObjMaxCallMonster = Data[GetCnt];			GetCnt++;
	gCusGameServer.m_ObjUserStartIndex = Data[GetCnt];			GetCnt++;
	gCusGameServer.m_CusObjectAttribute = Data[GetCnt];			GetCnt++;
	gCusGameServer.m_CusObjectSize = Data[GetCnt];				GetCnt++;
	LogAdd = (pLogAdd)Data[GetCnt];								GetCnt++;
	LogAddC = (pLogAddC)Data[GetCnt];							GetCnt++;
	LogAddTD = (pLogAddTD)Data[GetCnt];							GetCnt++;
	GCServerMsgAllType = (pGCServerMsgAllType)Data[GetCnt];		GetCnt++;
	CurrencyCompare = (pCurrencyCompare)Data[GetCnt];						GetCnt++;
	CurrencyGet = (pCurrencyGet)Data[GetCnt];								GetCnt++;
	CurrencyAdd = (pCurrencyAdd)Data[GetCnt];								GetCnt++;
	CurrencySub = (pCurrencySub)Data[GetCnt];								GetCnt++;
	gObjMoveGate = (pgObjMoveGate)Data[GetCnt];					GetCnt++;
	IsSafeZone = (pIsSafeZone)Data[GetCnt];						GetCnt++;
	ItemSerialCreateSend = (pItemSerialCreateSend)Data[GetCnt];	GetCnt++;
	gObjInventoryDeleteItem = (pgObjInventoryDeleteItem)Data[GetCnt];		GetCnt++;//2021-02-02增加,需配套0202以及以后的GS
	GCInventoryItemDeleteSend = (pGCInventoryItemDeleteSend)Data[GetCnt];	GetCnt++;//2021-02-02增加,需配套0202以及以后的GS
	CustomChatTargetSend = (pCustomChatTargetSend)Data[GetCnt];	GetCnt++;//2021-03-28增加,需配套0328以及以后的GS
	SetBFBData = (pSetBFBData)Data[GetCnt];						GetCnt++;//2021-11-19增加,需配套1119日以及以后的GS
	GetGensInfo = (pGetGensInfo)Data[GetCnt];					GetCnt++;//2022-01-21增加,需配套0121日以及以后的GS
	SetGensInfo = (pSetGensInfo)Data[GetCnt];					GetCnt++;//2022-01-21增加,需配套0121日以及以后的GS
	gObjCalCharacter = (pgObjCalCharacter)Data[GetCnt];			GetCnt++;//2022-03-25增加,需配套0325日以及以后的GS
	gObjSearchActiveEffectIndex = (pgObjSearchActiveEffectIndex)Data[GetCnt];		GetCnt++;//22-04-10增加(LV2使用)
	gObjRemoveBuffEffectIndex = (pgObjRemoveBuffEffectIndex)Data[GetCnt];			GetCnt++;//22-04-10增加(LV2使用)
	gObjApplyBuffEffectDurationIndex = (pgObjApplyBuffEffectDurationIndex)Data[GetCnt];			GetCnt++;//22-07-28日增加(LV2使用)
	NormalAddEXP = (pNormalAddEXP)Data[GetCnt];					GetCnt++;//22-07-28日增加
	MLAddEXP = (pMLAddEXP)Data[GetCnt];							GetCnt++;//22-07-28日增加
	CheckIsMLCharacterIndex = (pCheckIsMLCharacterIndex)Data[GetCnt];	GetCnt++;//22-07-28日增加
	UserChange = (pUserChange)Data[GetCnt];						GetCnt++;// LV2使用 [4/13/2023 Administrator]
	CGItemDropRequest = (pCGItemDropRequest)Data[GetCnt];		GetCnt++;// [5/30/2023 Administrator] LV2使用
	//
	GCItemDurSend = (pGCItemDurSend)Data[GetCnt];				GetCnt++;//  [7/30/2024 增加]
	GetItemItemOverlap = (pGetItemItemOverlap)Data[GetCnt];		GetCnt++;//  [7/30/2024 增加]
	//
	GCSendInsertInfo = (pGCSendInsertInfo)Data[GetCnt];			GetCnt++;//  [4/6/2025 增加]
	//
	GetVIPLV = (pGetVIPLV)Data[GetCnt];							GetCnt++;//  [6/1/2025 增加]
	UpDateVIPLV = (pUpDateVIPLV)Data[GetCnt];					GetCnt++;//  [6/1/2025 增加]
	GetItemAttrCopy = (pGetItemAttrCopy)Data[GetCnt];			GetCnt++;//  [6/1/2025 增加]
	//
	GCServerHotMsgAllType = (pGCServerHotMsgAllType)Data[GetCnt];GetCnt++;//  [1/23/2026 增加]
	//
	CustomSetIfState = (pCustomSetIfState)Data[GetCnt];			GetCnt++;//  [3/26/2026 增加] LV3才能使用
	CustomGetIfState = (pCustomGetIfState)Data[GetCnt];			GetCnt++;//  [3/26/2026 增加] LV3才能使用
	CustomDataSend = (pCustomDataSend)Data[GetCnt];				GetCnt++;//  [3/26/2026 增加] LV3才能使用
	CustomNpcDataSend = (pCustomNpcDataSend)Data[GetCnt];		GetCnt++;//  [3/26/2026 增加] LV3才能使用
	CustomDSDataSend = (pCustomDSDataSend)Data[GetCnt];			GetCnt++;//  [4/21/2026 增加] LV3才能使用
	//
	LogAddC(2,"[开发者] 获得GameServer数据");
}
//游戏数据初始化-GS启动时调用一次
MUDEVELOPERMODE_API void GameMainInit(HWND hWnd)		
{
	//给自己额外加的数据结构体初始化
	if (CusObjectAdd)
	{
		delete [] CusObjectAdd;
	}
	if(gCusGameServer.m_ObjMax>0)
	{
		CusObjectAdd = new _stCusObjectAdd[gCusGameServer.m_ObjMax];

		for (int i=0;i<gCusGameServer.m_ObjMax;i++)
		{
			memset(&CusObjectAdd[i],0,sizeof(_stCusObjectAdd));
		}
	}
#ifdef DEBUGMODE
	InitConsole();
#endif

	//sql连接初始化 2021-10-08日更新 需要使用请自己解除屏蔽
	/*
	if(gSQLConnect.Connect())
	{
		LogAddC(2,"[开发者] SQL连接成功");
	}
	*/
	LogAddC(2,"[开发者] 数据初始化");
#ifdef DEBUGMODE
	printf("[开发者] 数据初始化\n");
#endif
}
//游戏数据结束-关闭GS的时候调用一次
MUDEVELOPERMODE_API void GameMainFree()		
{
	//给自己额外加的数据结构体清除掉,释放内存
	if (CusObjectAdd)
	{
		delete [] CusObjectAdd;
	}
	CusObjectAdd = NULL;

#ifdef DEBUGMODE
	printf("[开发者] 数据析构\n");
#endif

}
//读取游戏配置文档(重载EGData的时候此函数也会被调用重载)
MUDEVELOPERMODE_API void GameLoad()	
{
	//读取配置
	GetPrivateProfileString("GameserverInfo","DB_JFColumn","积分",gGameData.strJFName,10,".//DataConfig.ini");
	GetPrivateProfileString("GameserverInfo","DB_YBColumn","元宝",gGameData.strYBName,10,".//DataConfig.ini");
	//
	gGameData.m_OpenKillCntSet=GetPrivateProfileInt("Set","OpenKillCntSet",0,CONFIG_FILE_PATH);
	gGameData.m_GetKillCntSet=GetPrivateProfileInt("Set","GetKillCntSet",0,CONFIG_FILE_PATH);
	gGameData.m_OpenOnlineReward=GetPrivateProfileInt("Set","OpenOnlineReward",0,CONFIG_FILE_PATH);
	gGameData.m_OnlineRewardType=GetPrivateProfileInt("Set","OnlineRewardType",0,CONFIG_FILE_PATH);
	gGameData.m_OnlineRewardCnt=GetPrivateProfileInt("Set","OnlineRewardCnt",0,CONFIG_FILE_PATH);
	gGameData.m_OnlineRewardTime=GetPrivateProfileInt("Set","OnlineRewardTime",1,CONFIG_FILE_PATH);
	gGameData.m_OnlineRewardMinLv=GetPrivateProfileInt("Set","OnlineRewardMinLv",0,CONFIG_FILE_PATH);
	if(gGameData.m_OnlineRewardTime <= 0 )
	{
		gGameData.m_OnlineRewardTime = 1;
	}
	if(gGameData.m_OnlineRewardType!=0 && gGameData.m_OnlineRewardType!=1)
	{
		gGameData.m_OnlineRewardType = 0;
	}

	gCustomJobBalance.Init();//角色平衡系统 载入文档!


	LogAddC(2,"[开发者] 配置文档载入成功!");

#ifdef DEBUGMODE
	printf("[开发者] 配置文档载入\n");
#endif
}
//玩家进入游戏(大师战盟朋友数据未获得,其他基本已经获得了)
MUDEVELOPERMODE_API void UserEnter(int aIndex)	
{
	_stCusObjectAdd *pCusObjectAdd = GetObjectStrucAdd(aIndex);
	_stCusObject *pCusObject = GetObjectStruct(aIndex);

	if(!pCusObject)
	{
		return;
	}
	//玩家自定义数据初始化
	if(pCusObjectAdd)
	{
		pCusObjectAdd->Clear();
	}

#ifdef DEBUGMODE
	printf("[开发者] 序号 %d 帐号 %s 名称 %s 登录游戏\n",aIndex,pCusObject->AccountID,pCusObject->Name);
#endif
}
//玩家数据保存(玩家下线,掉线,每隔10分钟等会调用)
MUDEVELOPERMODE_API void UserDataSave(int aIndex)	
{
	_stCusObject *pCusObject = GetObjectStruct(aIndex);
	_stCusObjectAdd *pCusObjectAdd = GetObjectStrucAdd(aIndex);
	if(!pCusObject || !pCusObjectAdd)
	{
		return;
	}

	if(gGameData.m_OpenOnlineReward)//在线获得奖励,下线或者保存的时候把获得的积分和元宝保存到数据库内
	{
		if(pCusObjectAdd->m_OnlineRewardCnt > 0)
		{
			CurrencyAdd(*pCusObject->DBNumber,pCusObjectAdd->m_OnlineRewardCnt,gGameData.m_OnlineRewardType );
			pCusObjectAdd->m_OnlineRewardCnt = 0;
		}
	}
#ifdef DEBUGMODE
	printf("[开发者] 序号 %d 帐号 %s 名称 %s 保存数据\n",aIndex,pCusObject->AccountID,pCusObject->Name);
#endif
}
//玩家能力汇总(游戏进入,等级升级,穿戴装备等时候会调用)
MUDEVELOPERMODE_API void UserCharacterSet(int aIndex)	
{
	_stCusObject *pCusObject = GetObjectStruct(aIndex);
	if(!pCusObject)
	{
		return;
	}

	/*
	//玩家穿戴装备的范围是0~INVETORY_WEAR_SIZE,一般都是0~15
	//0代表左的武器	1代表右边的武器 2~6分别代表 头盔 铠甲 护腿 护手 鞋子
	//7代表翅膀 8代表守护 9代表项链 10 代表左边戒指 11代表右边戒指 12代表坐骑 1314代表左右耳环
	
	//此代表循环所有身上穿着的装备
	for(int i=0;i<INVETORY_WEAR_SIZE;i++)
	{
	}
	//此代表循环所有背包的装备,不包含个人商店
	for(int i=INVETORY_WEAR_SIZE;i<MAIN_INVENTORY_SIZE;i++)
	{
	}
	//旗帜是戒指,那么使用10和11 这2个位置,这个写法效果只会加一次
	//此功能是检测如果佩戴了旗帜而且是会员的,那么增加攻击力30%和增加双倍概率30%
	if(pCusObject->pInventory[10].m_Type == ITEMGET(13,20)  && pCusObject->pInventory[10].m_Level == 3)//记住了调用pInventory成员前面不用加*这个指针符号
	{
		int Number = pCusObject->pInventory[10].m_Number;//必须使用int类型,因为m_Number成员是DWORD类型,DWORD类型不会是负数的,int类型有负数所以才能分别是否为会员道具!写错了,是ULONG类型,但是也不会有负数,32位等同于DWORD
		if(Number < 0)//会员
		{
			(*pCusObject->m_CustomItemBuffer).AttackUpPer += 30;
			(*pCusObject->m_CustomItemBuffer).DoubleAttRate +=30;
		}
	}
	else if(pCusObject->pInventory[11].m_Type == ITEMGET(13,20)  && pCusObject->pInventory[11].m_Level == 3)
	{
		int Number = pCusObject->pInventory[11].m_Number;//必须使用int类型,因为m_Number成员是DWORD类型,DWORD类型不会是负数的,int类型有负数所以才能分别是否为会员道具!写错了,是ULONG类型,但是也不会有负数,32位等同于DWORD
		if(Number < 0)//会员
		{
			(*pCusObject->m_CustomItemBuffer).AttackUpPer += 30;
			(*pCusObject->m_CustomItemBuffer).DoubleAttRate +=30;
		}
	}
	*/
	
	
#ifdef DEBUGMODE
	//这个调用太多了,屏蔽
	//printf("[开发者] 序号 %d 帐号 %s 名称 %s 数据属性设置\n",aIndex,pCusObject->AccountID,pCusObject->Name);
#endif
}
//杀死玩家,aIndex是胜利者,aTargetIndex是死亡者
MUDEVELOPERMODE_API void UserPlayerKiller(int aIndex, int aTargetIndex)	
{
	_stCusObject *pCusObject = GetObjectStruct(aIndex);
	_stCusObject *pCusTargetObject = GetObjectStruct(aTargetIndex);
	if(!pCusObject || !pCusTargetObject)
	{
		return;
	}



#ifdef DEBUGMODE
	if(pCusObject && pCusTargetObject)
	{
		printf("[开发者] 序号 %d 帐号 %s 名称 %s 击杀了 序号 %d 帐号 %s 名称 %s\n",aIndex,pCusObject->AccountID,pCusObject->Name,aTargetIndex,pCusTargetObject->AccountID,pCusTargetObject->Name);
	}
#endif

}
//LV2接口,杀死玩家是否红名,aIndex是胜利者,aTargetIndex是死亡者 返回FALSE PK不红名 返回TRUE不做调整使用GS内部功能 [2/19/2023 Administrator]
MUDEVELOPERMODE_API BOOL UserPKLevelCheck(int aIndex, int aTargetIndex)	
{
	_stCusObject *pCusObject = GetObjectStruct(aIndex);
	_stCusObject *pCusTargetObject = GetObjectStruct(aTargetIndex);
	if(!pCusObject || !pCusTargetObject)
	{
		return TRUE;
	}
	return TRUE;
}
//是否可以攻击,返回TRUE可以攻击,返回FALSE不可以攻击
MUDEVELOPERMODE_API BOOL GameCanAttack(int aIndex, int aTargetIndex, CMagicInf* lpMagic)	
{
	_stCusObject *pCusObject = GetObjectStruct(aIndex);
	_stCusObject *pCusTargetObject = GetObjectStruct(aTargetIndex);
	if(!pCusObject || !pCusTargetObject)
	{
		return TRUE;
	}

	if(gGameData.m_OpenKillCntSet)//限制指定杀人数无法攻击
	{
		int PK_Count = *pCusObject->m_PK_Count;
		if(PK_Count >= gGameData.m_GetKillCntSet)
		{
			return FALSE;
		}
	}

#ifdef DEBUGMODE
	printf("[开发者] 序号 %d 名称 %s 攻击 序号 %d 名称 %s\n",aIndex,pCusObject->Name,aTargetIndex,pCusTargetObject->Name);
#endif
	return TRUE;
}
//设置伤害
MUDEVELOPERMODE_API int GameDamageSet(int aIndex, int aTargetIndex, CMagicInf* lpMagic,BOOL bCombo,int AttackDamage)
{
	_stCusObject *pCusObject = GetObjectStruct(aIndex);
	_stCusObject *pCusTargetObject = GetObjectStruct(aTargetIndex);
	if(!pCusObject || !pCusTargetObject)
	{
		return AttackDamage;
	}

	AttackDamage = gCustomJobBalance.JobBalance(aIndex, aTargetIndex, AttackDamage);//职业平衡系统


#ifdef DEBUGMODE
	if(*pCusObject->Type == OBJ_USER)//同时确保是攻击者是玩家
	{
		//printf("生命 %f 魔法 %f AG %d /n",*pCusObject->Life,*pCusObject->Mana,*pCusObject->BP);
		printf("[开发者] 序号 %d 帐号 %s 名称 %s 攻击 序号 %d 名称 %s [伤害 %d]\n",aIndex,pCusObject->AccountID,pCusObject->Name,aTargetIndex,pCusTargetObject->Name,AttackDamage);
	}
#endif
	return AttackDamage;
}
//设置伤害(这个接口是所有伤害加总之后的地方,这个接口使用完毕就开始计算扣血了)
//从这里走的伤害,如果额外增加了伤害,请自行使用pCusObject->Life去扣除新增的伤害,不然客户端显示会有问题
//同时从这里走的伤害是无视SD的
//一般用来统计伤害比较好
MUDEVELOPERMODE_API int GameDamageSet2(int aIndex, int aTargetIndex, CMagicInf* lpMagic,BOOL bCombo,int AttackDamage)
{
	_stCusObject *pCusObject = GetObjectStruct(aIndex);
	_stCusObject *pCusTargetObject = GetObjectStruct(aTargetIndex);
	if(!pCusObject || !pCusTargetObject)
	{
		return AttackDamage;
	}

#ifdef DEBUGMODE
	if(*pCusObject->Type == OBJ_USER)//同时确保是攻击者是玩家
	{
		//printf("生命 %f 魔法 %f AG %d /n",*pCusObject->Life,*pCusObject->Mana,*pCusObject->BP);
		printf("[开发者] 序号 %d 帐号 %s 名称 %s 攻击 序号 %d 名称 %s [伤害 %d]\n",aIndex,pCusObject->AccountID,pCusObject->Name,aTargetIndex,pCusTargetObject->Name,AttackDamage);
	}
#endif
	return AttackDamage;
}
//每隔1秒钟运行一次
MUDEVELOPERMODE_API void GameRun()
{
	DWORD NowTick = ::GetTickCount() ;//单位是毫秒


	if(gGameData.m_OpenOnlineReward > 0)//在线获得奖励
	{
		for (int i= gCusGameServer.m_ObjUserStartIndex;i<gCusGameServer.m_ObjMax;i++)//循环检测所有的玩家
		{
			_stCusObject *pCusObject = GetObjectStruct(i);
			_stCusObjectAdd *pCusObjectAdd = GetObjectStrucAdd(i);

			if(pCusObject && pCusObjectAdd)//结构体正常获取
			{
				if(gObjIsConnected(i))//确保在线
				{
					if (*pCusObject->OffLine  == FALSE)//不能处于离线挂机状态
					{
						if(*pCusObject->Level >= gGameData.m_OnlineRewardMinLv)//大于等于指定等级
						{
							if((NowTick-pCusObjectAdd->m_OnlineTick) >= (DWORD)(10*1000*gGameData.m_OnlineRewardTime))//最低10秒一次
							{
								pCusObjectAdd->m_OnlineRewardCnt += gGameData.m_OnlineRewardCnt;//记录获得奖励,下线或者保存的时候才会真正的保存和记录到数据库
								pCusObjectAdd->m_OnlineTick = NowTick;//记录新的时间

								if (gGameData.m_OnlineRewardType == 0)
								{
									GCServerMsgAllType(i,3,FALSE,"获得 %d %s,下线后生效",gGameData.m_OnlineRewardCnt,gGameData.strJFName);
								}
								else if (gGameData.m_OnlineRewardType == 1)
								{
									GCServerMsgAllType(i,3,FALSE,"获得 %d %s,下线后生效",gGameData.m_OnlineRewardCnt,gGameData.strYBName);
								}

							}
						}
					}
				}
			}
		}
	}
#ifdef DEBUGMODE
	//printf("[开发者] Run函数一秒一次\n");
#endif
}
//怪物死亡掉落 返回TRUE,使用开发者代码自己写的掉落,返回FALSE回GS继续往下掉落
//aIndex代表怪物的编号
//aTargetIndex代表最后一击打死怪物玩家的编号
MUDEVELOPERMODE_API BOOL MonsterDieGiveItem(int aIndex, int aTargetIndex)
{
	_stCusObject *pCusObject = GetObjectStruct(aIndex);
	_stCusObject *pCusTargetObject = GetObjectStruct(aTargetIndex);
	if(!pCusObject || !pCusTargetObject)
	{
		return FALSE;
	}

	/*
	if(*pCusObject->Class == 20)//雪人王
	{
		//杀死雪人王必定掉,13全属性卓越大天使剑 - 仅仅作为例子使用!
		ItemSerialCreateSend(aIndex,*pCusObject->MapNumber,*pCusObject->X,*pCusObject->Y,ITEMGET(0,19),13,0,1,1,7,aTargetIndex,63,0);
		return TRUE;
	}
	*/
#ifdef DEBUGMODE
	printf("[开发者] 玩家 %s 击杀了 怪物 %s\n",pCusTargetObject->Name,pCusObject->Name);
#endif
	return FALSE;
}
//2021-03-28增加此接口
//点击NPC触发 返回TRUE那么点击NPC的函数结束,返回FALSE回GS继续往下走触发其他扩展中调用的NPC函数
//aNpcIndex代表怪物或者NPC的编号
//aIndex代表怪物的编号
MUDEVELOPERMODE_API BOOL CalNpcTalk(int aNpcIndex ,int aIndex)
{
	_stCusObject *pCusObject = GetObjectStruct(aIndex);
	_stCusObject *pCusTargetObject = GetObjectStruct(aNpcIndex);
	if(!pCusObject || !pCusTargetObject)
	{
		return FALSE;
	}
	
#ifdef DEBUGMODE
	//怪物和NPC的在monster.txt中的编号通过 pCusObject->Class 获得,比如魔王昆顿编号就是275
	printf("[开发者] 玩家 %s 点击了 NPC/怪物 %s\n",pCusObject->Name,pCusTargetObject->Name);
	CustomChatTargetSend(aNpcIndex,"欢迎光临,祝你有个好心情!",aIndex);
#endif
	return FALSE;
}
//2021-10-08增加付费接口,开发者LV2开通后使用
//返回FALSE 那么就继续返回走系统内置的命令和聊天系统
//返回TRUE 那么就到此为止,一般用于命令
MUDEVELOPERMODE_API BOOL GameChat(BYTE * DATA,int aIndex)
{
	_stCusObject *pCusObject = GetObjectStruct(aIndex);
	if(!pCusObject)
	{
		return FALSE;
	}
	PMSG_CHATDATA * lpChat = (PMSG_CHATDATA*)DATA;

	int slen = strlen(lpChat->chatmsg);
	if ( slen < 1 )return FALSE;
	if ( slen > 59 )
	{
		return FALSE;
	}

#ifdef DEBUGMODE
	if (slen > 2 && lpChat->chatmsg[0] =='/')
	{
		char strchatmsg[61] ={0};
		memcpy(strchatmsg,lpChat->chatmsg,60);

		char strCMD[60] ={0};
		char strArg1[60] ={0};
		char strArg2[60] ={0};
		SplitStr(strchatmsg,strCMD,0);

		if(!strcmp(strCMD,"/测试命令"))//测试命令 参数1 参数2
		{
			SplitStr(strchatmsg,strArg1,1);// /命令 BODY
			SplitStr(strchatmsg,strArg2,2);// /命令 BODY
			int intarg1 = atol(strArg1);//字符串转为数值
			int intarg2 = atol(strArg2);//字符串转为数值
			printf("[开发者] 玩家 %s 使用命令 %s 参数1[%s-%d] 参数2[%s-%d]\n",pCusObject->Name,strCMD,strArg1,intarg1,strArg2,intarg2);

			return TRUE;//返回TRUE后续GS内函数不再调用
		}	
	}
	printf("[开发者] 玩家 %s 说话 %s\n",pCusObject->Name,lpChat->chatmsg);
#endif

	return FALSE;
}
//2021-10-08增加付费接口,开发者LV2开通后使用
//iEffectIndex是状态ID,请参照随源码附送的buffect.txt,例子iEffectIndex是3就代表幻影导师效果
//此函数可以直接改变状态的数值
MUDEVELOPERMODE_API void GameBufferAdd(int aIndex,int &iEffectIndex, BYTE &btEffectType1, int &iValue1, BYTE &btEffectType2, int &iValue2, int &iDuration)
{
	_stCusObject *pCusObject = GetObjectStruct(aIndex);
	if(!pCusObject)
	{
		return;
	}

#ifdef DEBUGMODE
	printf("[开发者] 玩家 %s 状态ID %d (功能1 %d 数值1 %d) (功能2 %d 数值2 %d) 时间 %d秒\n",pCusObject->Name,iEffectIndex, btEffectType1, iValue1, btEffectType2, iValue2, iDuration);
	if (iEffectIndex==3)//幻影导师npc状态
	{
		iDuration += 600;//增加10分钟
		//iValue1 += 9999;
		//iValue2 += 9999;
	}
#endif

}
// 物品死亡掉落 LV2使用 [5/30/2023 Administrator]
//返回FALSE使用系统内置的死亡掉落物品判断,返回TRUE不再使用系统死亡掉落物品,自己写
//itemdrop为0的时候说明符合死亡掉落物品,itemdrop是GS内判断好的符合条件下才设置0可以掉落物品,一般不建议自己乱改随意掉落物品
MUDEVELOPERMODE_API BOOL UseDieDropItem(int aIndex,int itemdrop)
{
	_stCusObject *pCusObject = GetObjectStruct(aIndex);
	if(!pCusObject)
	{
		return FALSE;
	}
	/*
	//以下为原始掉落代码,可以自己修改为自己喜欢的
	int count=0;
	int number=0;
	int dropresult=0;
	CItem * pItem = NULL;

	if( itemdrop == 0 )
	{	
		if( *pCusObject->m_PK_Level >= 4 )//红名才会掉身上装备
		{
			count=INVETORY_WEAR_SIZE*2;//循环次数,有时候不掉就是因为循环次数中没有循环到可以掉落的物品
			while(count--)	
			{
				number = (rand()%INVETORY_WEAR_SIZE);
				pItem = &pCusObject->pInventory[number];
				if( pItem->m_Type >= 0
					&& !(( pItem->m_JewelOfHarmonyOption & 0xF0 ) >> 4))//强化属性道具不掉
				{
					PMSG_ITEMTHROW lpMsg;
					lpMsg.Ipos = number;
					lpMsg.px = *pCusObject->X;
					lpMsg.py = *pCusObject->Y;
					if(CGItemDropRequest(&lpMsg,*pCusObject->m_Index,1)==1)
					{
#ifdef DEBUGMODE
						printf("[开发者] 玩家 %s 死亡掉落穿戴物品 位置%d\n",pCusObject->Name,number);
#endif
						dropresult = 1;
						break;//
					}
				}
			}
		}
		//以上不掉,那么就掉背包和个人商店里的物品
		if( dropresult == 0 )
		{
			count=(INVENTORY_SIZE-INVETORY_WEAR_SIZE);//循环次数,有时候不掉就是因为循环次数中没有循环到可以掉落的物品
			while(count--)	
			{
				number = INVENTORY_SIZE+(rand()%(INVENTORY_SIZE-INVETORY_WEAR_SIZE));
				pItem = &pCusObject->pInventory[number];
				if( pItem->m_Type >= 0
					&& !(( pItem->m_JewelOfHarmonyOption & 0xF0 ) >> 4))//强化属性道具不掉
				{
					if(pItem->m_Type >= ITEMGET(13,20) && (pItem->m_Level >= 1 && pItem->m_Level <= 2 ))//出身赠送的指环不掉落
					{
						continue;
					}

					PMSG_ITEMTHROW lpMsg;
					lpMsg.Ipos = number;
					lpMsg.px = *pCusObject->X;
					lpMsg.py = *pCusObject->Y;
					if(CGItemDropRequest(&lpMsg,*pCusObject->m_Index,1)==1)
					{
						dropresult = 1;
						LogAddTD("[%s][%s] User Die Item Drop",pCusObject->AccountID,pCusObject->Name);
#ifdef DEBUGMODE
						printf("[开发者] 玩家 %s 死亡掉落背包物品 位置%d\n",pCusObject->Name,number);
#endif
						break;
					}
				}
			}
		}
	}
	if (dropresult == 1)
	{
		return TRUE;//返回TRUE不再使用系统死亡掉落物品,使用自己的代码处理完毕了
	}
	*/
	//返回FALSE代表
	return FALSE;
}
// 付费接口,开发者LV2开通后使用 [9/8/2024 增加]
// 玩家死后复活的时候设置地图和坐标
//返回1,根据当前地图寻找安全区内的坐标并设置,如果当前地图不是拥有安全区的地图,请设置地图编号为有安全区的并返回1
//返回2,在当前地图中死亡位置附近10范围内随机获得坐标
//返回3,自己设置,不设置就是原地复活
//返回其他,由系统内置决定
MUDEVELOPERMODE_API int UserDieRegenMap(int aIndex)
{

	return 0;
}

//点击NPC后获取信息  [LV3才能使用]
//iMonsterClass是NPC的ID编号,范围是1250~1299
MUDEVELOPERMODE_API BOOL GameNpcTalk(int aIndex, int iMonsterClass)
{
	//printf("点击NPC  %d\n",iMonsterClass);
	switch(iMonsterClass)//点击了编号是1259的NPC
	{
	case 1257:
		{
			CustomSetIfState(aIndex,ENUM_NPCTALK_CUSTOM_TEST1);//设置玩家的状态为 ENUM_NPCTALK_CUSTOM_TEST1
			CustomNpcDataSend(aIndex,ENUM_NPCTALK_CUSTOM_TEST1,0,0,0,0);
			return TRUE;
		}break;
	}
	return FALSE;//如果没有点到自己设置的NPC,请一定要返回FALSE
}

//接受客户端发送的0XBE封包数据  [LV3才能使用]
MUDEVELOPERMODE_API void ServerReciveData(BYTE *ReceiveBuffer, int aIndex)
{
	PMSG_DEFAULT2 * lpDef = (PMSG_DEFAULT2 *)ReceiveBuffer;
//#ifdef DEBUGMODE
//	printf("[开发者] 主协议的子封包 %d-%d\n",lpDef->subcode,aIndex);
//#endif 
	switch(lpDef->subcode)
	{
	case 0:
		{
			if (gObjIsConnected(aIndex))//确保是正常的角色 而且在线
			{
				_stCusObject *pCusObject = GetObjectStruct(aIndex);
				if(!pCusObject)
				{
					return;
				}
				if( *pCusObject->CloseCount >= 0) 
				{
					return;
				}
				PMSG_TEST_REQ  * lpMsg = (PMSG_TEST_REQ *)ReceiveBuffer;
/*#ifdef DEBUGMODE
				printf("[开发者] 封包接受的数据是 [%d-%d-%d-%d]\n",lpMsg->Data[0],lpMsg->Data[1],lpMsg->Data[2],lpMsg->Data[3]);
#endif*/ 
				int iUse = 0;
				short shUseType = 0;
				CustomGetIfState(aIndex,iUse,shUseType);
				//注意:使用NPC的时候一定要设置好CustomSetIfState,这样客户端发送封包的时候可以校验玩家在哪个NPC那边
				//		如果是点击左下角的活动UI可以不用CustomSetIfState,如果不用CustomSetIfState,那么一旦接受封包发现iUse == 1那么说明玩家在交易或使用NPC,那么就不能使用继续互动,不然会导致复制什么的
				if (iUse == 1 && shUseType == ENUM_NPCTALK_CUSTOM_TEST1)//必须是点击了这个NPC的状态才行
				{
					if (rand()%2 ==0 ) //0XC1测试封包
					{
						PMSG_TEST_RESULT pMsg = {0};
						pMsg.h.set((LPBYTE)&pMsg,0xBE,0x00,sizeof(pMsg));//0x00子封包
						pMsg.Data[0] = 10;//4个测试数据
						pMsg.Data[1] = 20;
						pMsg.Data[2] = 30;
						pMsg.Data[3] = 40;
						CustomDataSend(aIndex,(LPBYTE)&pMsg,sizeof(pMsg));//发送封包到客户端
						// 测试封包发送给DS [4/21/2026 Hugo]
						if (CustomDSDataSend)
						{
							PMSG_DS_TEST_RESULT pMsg2 = {0};
							pMsg2.h.set((LPBYTE)&pMsg2,0xDF,0x00,sizeof(pMsg2));//修改为0xDF 封包 0x00子封包
							pMsg2.shIndex = aIndex ;//把玩家的编号一起发给DS
							pMsg2.Data[0] = 10;//4个测试数据
							pMsg2.Data[1] = 20;
							pMsg2.Data[2] = 30;
							pMsg2.Data[3] = 40;
							CustomDSDataSend((LPBYTE)&pMsg2,sizeof(pMsg2));//发送封包到客户端
						}
					}
					else	//0xC2测试封包
					{
						PWMSG_TEST_RESULT pMsg = {0};
						pMsg.h.set((LPBYTE)&pMsg,0xBE,0x01,sizeof(pMsg));//0x01子封包
						pMsg.Data[0] = 4;//4个测试数据
						pMsg.Data[1] = 3;
						pMsg.Data[2] = 2;
						pMsg.Data[3] = 1;
						CustomDataSend(aIndex,(LPBYTE)&pMsg,sizeof(pMsg));//发送封包到客户端
						// 测试封包发送给DS [4/21/2026 Hugo]
						if (CustomDSDataSend)
						{
							PWMSG_DS_TEST_RESULT pMsg2 = {0};
							pMsg2.h.set((LPBYTE)&pMsg2,0xDF,0x01,sizeof(pMsg2));//修改为0xDF 封包 0x01子封包
							pMsg2.shIndex = aIndex ;//把玩家的编号一起发给DS
							pMsg2.Data[0] = 4;//4个测试数据
							pMsg2.Data[1] = 3;
							pMsg2.Data[2] = 2;
							pMsg2.Data[3] = 1;
							CustomDSDataSend((LPBYTE)&pMsg2,sizeof(pMsg2));//发送封包到客户端
						}
					}
					
				}
			}
		}
		break;
	}
}
//接受DS发送过来的0XDF封包数据  [LV3才能使用]
MUDEVELOPERMODE_API void DSServerReciveData(BYTE *ReceiveBuffer)
{
	// 通过封包传送角色index,类型是short,然后接受封包的时候要检测接受的角色index是否正常 [4/21/2026 Hugo]
	// short iIndex = xxxx; //通过封包 ReceiveBuffer 传递的index获取
	//if (!gObjIsConnected(aIndex)) return ; //不在线的角色受的封包不做任何动作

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
			short iIndex = lpMsg->shIndex;
			if (!gObjIsConnected(iIndex)) return ; //不在线的角色受的封包不做任何动作
//#ifdef DEBUGMODE
			//printf("[开发者] 接受 DS 发送的0xC1封包 数据 [%d-%d-%d-%d]\n",lpMsg->Data[0],lpMsg->Data[1],lpMsg->Data[2],lpMsg->Data[3]);
//#endif //
		}

		break;
	case 0x1:
		{
			PWMSG_DS_TEST_RESULT  * lpMsg = (PWMSG_DS_TEST_RESULT *)ReceiveBuffer;
			short iIndex = lpMsg->shIndex;
			if (!gObjIsConnected(iIndex)) return ; //不在线的角色受的封包不做任何动作
//#ifdef DEBUGMODE
			//printf("[开发者] 接受 DS 发送的0xC2封包 数据 [%d-%d-%d-%d]\n",lpMsg->Data[0],lpMsg->Data[1],lpMsg->Data[2],lpMsg->Data[3]);
//#endif //
		}	
		break;
	};
}