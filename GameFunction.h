#pragma once

//作用:记录日志
//例子
//LogAddC(2,"获得 %d 积分",2);
//最后显示一个红色的日志"获得 2 积分"
typedef void (*pLogAdd)(char* szLog,...);		//记录日志,不记录时间
typedef void (*pLogAddC)(BYTE color, char* szLog, ...);		//记录日志,第一个参数是颜色范围2~7代表几种颜色,2是红色,其他自己测试
typedef void (*pLogAddTD)(char* szLog, ...);	//记录日志,同时记录时间
extern pLogAdd		LogAdd;
extern pLogAddC		LogAddC;
extern pLogAddTD	LogAddTD;


//作用:发送文字/公告给玩家
//aIndex是帐号序号 
//Type是公告种类,0是黄色左下角显示 1是白色左下角显示 2是蓝色左下角显示 3透明色左下角显示 4黄色屏幕中间显示
//SendALL,TRUE是发给所有的本线在线玩家,FALS是只发给指定的aIndex
//szNotice 是字符串
//例子:
//GCServerMsgAllType(9000,4,TRUE,"恭喜玩家 %s 上线了!","奇迹GM");
typedef void (*pGCServerMsgAllType)(int aIndex, BYTE Type, BOOL SendALL,char * szNotice, ...);
extern pGCServerMsgAllType		GCServerMsgAllType;

//DBNumber是帐号的数据编号(就是_stCusObject结构体内的DBNumber)
//iValue是具体的数值
//Type是0是积分1是元宝
//这4个函数需要调用数据库,会有延迟,千万不能频繁调用,否则导致数据库反应不过来,游戏就会卡主,那么一些数据就无法保存,引发严重后果!
typedef int (*pCurrencyCompare)(int DBNumber ,int iValue,BYTE Type);//检测帐号是否拥有指定数量的积分/元宝,返回1有用,返回0没有那么多
typedef int (*pCurrencyGet)(int DBNumber ,int iValue,BYTE Type);//获取帐号拥有的积分/元宝
typedef void (*pCurrencyAdd)(int DBNumber ,int iValue,BYTE Type);//给帐号增加指定数量的积分/元宝
typedef void (*pCurrencySub)(int DBNumber ,int iValue,BYTE Type);//给帐号减少指定数量的积分/元宝
extern pCurrencyCompare CurrencyCompare;
extern pCurrencyGet CurrencyGet;
extern pCurrencyAdd CurrencyAdd;
extern pCurrencySub CurrencySub;

//作用:移动指定玩家到指定gt,gt一般对应地图以及XY
//aIndex是帐号序号
//gt是gate.txt内的GateNumber,每个代表一个地图位置,一般17代表大陆安全区
typedef BOOL (*pgObjMoveGate)(int aIndex, int gt);
extern pgObjMoveGate gObjMoveGate;

//作用:检测玩家是否在安全区
//aIndex是帐号序号
typedef BOOL (*pIsSafeZone)(int aIndex);
extern pIsSafeZone IsSafeZone;

//作用:掉落物品->注意镶嵌洞数这里无法设置,掉出来之后系统会根据commonserver.cfg内的设置加洞
//aIndex是怪物或者玩家的序号
//MapNumber是地图编号,227是直接发送到背包
//XY对应坐标
//type是物品ID
//level是物品等级
//dur是耐久,0~255,不知道怎么设置就写0,内部会自己设置
//op1设置1是有技能设置0无技能
//op2设置1是有幸运设置0是无幸运
//op3设置追加,1~7对应追加4~28
//LootIndex指定可以捡取此物品的玩家序号,指定后地上的物品必须要等此玩家先捡取,或者等待一段时间后别的玩家才能捡取,如果设置-1那么就是不限制
//NewOption卓越数值0~63
//SetOption套装0,5,6,9,10
//lDuration 限时使用,单位分钟或者是指定日期,0永久物品,,根据GM工具菜单上面的[属性概率计算器]生成
//dwEventIndex	一般设置0
//SocketOption	镶嵌洞数的数组,默认要是5个BYTE,不用设置NULL
//MainAttribute	镶嵌等用的荧光属性,不用设置0
//HarmonyOption	强化属性.不用设置0
//ItemOptionEx 380属性,不用设置0
//ItemBindAtt	绑定等功能,根据GM工具菜单上面的[属性概率计算器]生成
//ItemDropFlag	这个一般设置0就好了
//ItemDropData	一般也设置0
typedef void (*pItemSerialCreateSend)(int aIndex, BYTE MapNumber, BYTE x, BYTE y, int type, BYTE level, BYTE dur, BYTE Op1, BYTE Op2, BYTE Op3, int Lootindex, BYTE NewOption, BYTE SetOption, 
	long lDuration, DWORD dwEventIndex, BYTE SocketOption[], BYTE MainAttribute, WORD HarmonyOption, BYTE ItemOptionEx, BYTE ItemBindAtt, 
	ENUM_ITEM_DROP_SOURCE ItemDropFlag, DWORD ItemDropData);
extern pItemSerialCreateSend ItemSerialCreateSend;

//作用:删除背包内的物品
//aIndex是帐号序号
//itempos代表物品的序号,0~INVENTORY_SIZE
typedef BYTE (*pgObjInventoryDeleteItem)(int aIndex,int itempos);
extern pgObjInventoryDeleteItem gObjInventoryDeleteItem;

//作用:删除背包内的物品后发送封包给客户端,让客户端知晓
//aIndex是帐号序号
//pos代表物品的序号,0~INVENTORY_SIZE
//flag一般设置为1
typedef void (*pGCInventoryItemDeleteSend)(int aIndex, BYTE pos, BYTE flag);
extern pGCInventoryItemDeleteSend GCInventoryItemDeleteSend;

//作用:让NPC和怪物说话,如果让NPC说话,请不要在客户端里的CustomNewMonster.z里给此NPC添加说话文字-21-03-28增加
//aTargetIndex是怪物或者NPC的序号
//szChat说话的文字,最多59个字符,29个字,超过无效
//senduser是玩家的序号,用于接受
typedef void (*pCustomChatTargetSend)(int aTargetIndex, char * szChat, int senduser);
extern pCustomChatTargetSend CustomChatTargetSend;

//21-11-19日增加
//作用:让冰攻城城主变更,使用此函数后所有连接同一个js的所有gs都会一起更新,注意数据库不会更新,请自己自行同时修改数据库的城主数据
//CZName是城主名称,不能超过10个字符
//CZGuildName是城主战盟名称,不能超过10个字符
//CZGuildNumber是城主的战盟编号
//战盟名称和战盟编号必须配对好的,不能乱搭配
typedef void (*pSetBFBData)(char *CZName,char *CZGuildName,int CZGuildNumber);
extern pSetBFBData SetBFBData;

//22-01-21日增加
//作用:获得家族信息和家族点数
//aIndex是帐号序号
//GenType获得家族种类
//GenPoint获得家族点数
//以下方式获得点数
//int GenType,GenPoint;	GetGensInfo(aIndex,GenType,GenPoint);
typedef void (*pGetGensInfo)(int aIndex,int &GenType,int &GenPoint);
extern pGetGensInfo GetGensInfo;

//22-01-21日增加
//作用:设置家族点数增加
//aIndex是帐号序号
//GenPoint需要增加的家族点数
typedef void (*pSetGensInfo)(int aIndex,int GenPoint);
extern pSetGensInfo SetGensInfo;

//22-03-25日增加
//作用:设置角色各种属性
//aIndex是帐号序号
typedef void (*pgObjCalCharacter)(int aIndex);
extern pgObjCalCharacter gObjCalCharacter;

//22-04-10日增加(LV2使用)
//作用:检测玩家是否拥有某种buffer状态
//aIndex是帐号序号
//iEffectIndex是buffer状态的编号
//如果有返回1没有返回0
typedef BYTE (*pgObjSearchActiveEffectIndex)(int aIndex, int iEffectIndex);
extern pgObjSearchActiveEffectIndex gObjSearchActiveEffectIndex;
//作用:删除玩家的一种buffer状态
//aIndex是帐号序号
//iEffectIndex是buffer状态的编号
//删除成功返回1删除失败返回0
typedef BYTE (*pgObjRemoveBuffEffectIndex)(int aIndex, int iEffectIndex);
extern pgObjRemoveBuffEffectIndex gObjRemoveBuffEffectIndex;

//22-07-28日增加(LV2使用)
//aIndex是帐号序号
//iEffectIndex是buffer状态的编号
//btEffectType1	属性编号(请自己通过GameBufferAdd函数自己测试去获取属性编号)
//iValue1		属性数值
//btEffectType2	属性编号
//iValue2		属性数值
//iDuration		持续时间,单位秒
//如果有返回1没有返回0
typedef BYTE (*pgObjApplyBuffEffectDurationIndex)(int aIndex, int iEffectIndex, BYTE btEffectType1, int iValue1, BYTE btEffectType2, int iValue2, int iDuration);
extern pgObjApplyBuffEffectDurationIndex gObjApplyBuffEffectDurationIndex;

//22-07-28日增加
//增加普通经验
//aIndex是帐号序号
typedef void (*pNormalAddEXP)(int iIndex, DWORD iAddExp);
extern pNormalAddEXP NormalAddEXP;
//增加大师经验
//aIndex是帐号序号
typedef void (*pMLAddEXP)(int iIndex, __int64 iAddExp);
extern pMLAddEXP MLAddEXP;
//检测是否为大师角色,返回1是,返回0不是
//aIndex是帐号序号
typedef int (*pCheckIsMLCharacterIndex)(int iIndex);
extern pCheckIsMLCharacterIndex CheckIsMLCharacterIndex;

//[4/13/2023 增加支持角色变身(LV2使用),请注意变身有些怪物会导致攻速异常]
//aIndex是帐号序号
//ChangeID 代表怪物编号
typedef int (*pUserChange)(int iIndex,int ChangeID);
extern pUserChange UserChange;

//[5/30/2023 扔出物品函数](LV2使用)
//lpMsg是封包
//aIndex是帐号序号
//drop_type 0是扔出 1是死亡掉落物品
typedef BOOL (*pCGItemDropRequest)(PMSG_ITEMTHROW * lpMsg, int aIndex, BOOL drop_type);
extern pCGItemDropRequest CGItemDropRequest;

// 发送物品耐久封包给客户端 [7/30/2024 ]
//aIndex是帐号序号
//pos是背包内的位置
//dur是耐久
//flag 一般设置0
typedef void (*pGCItemDurSend)(int aIndex, BYTE pos, BYTE dur, BYTE flag);
extern pGCItemDurSend GCItemDurSend;

// 获取物品的最大可叠加数量,0就是不可以叠加 [7/30/2024]
//item_num是物品的编号
typedef BYTE (*pGetItemItemOverlap)(int item_num);
extern pGetItemItemOverlap GetItemItemOverlap;

// 通知客户端保管箱接受到了物品 [4/6/2025 增加]
typedef void (*pGCSendInsertInfo)(int aIndex);
extern pGCSendInsertInfo GCSendInsertInfo;

//获取VIP等级//  [6/1/2025 增加]
typedef BYTE (*pGetVIPLV)(int aIndex);
extern pGetVIPLV GetVIPLV;

//设置玩家到指定VIP等级并更新到客户端显示//  [6/1/2025 增加]
typedef void (*pUpDateVIPLV)(int aIndex,BYTE NewVipLv);
extern pUpDateVIPLV UpDateVIPLV;

//获取item(kor).txt中的物品结构体,此结构体为复制品无法修改,只能读取数据//  [6/1/2025 增加]
typedef const ITEM_ATTRIBUTE * (*pGetItemAttrCopy)(int item_num);
extern pGetItemAttrCopy GetItemAttrCopy;

//作用:发送文字/公告到F9
//aIndex是帐号序号 
//Type是公告种类,具体看ENUM_HOT_MESSAGE_TYPE
//szNotice 是字符串
//例子:
//GCServerMsgAllType(9000,4,TRUE,"恭喜玩家 %s 上线了!","奇迹GM");
typedef void (*pGCServerHotMsgAllType)(int aIndex, ENUM_HOT_MESSAGE_TYPE Type, LPCCH szNotice, ...);
extern pGCServerHotMsgAllType		GCServerHotMsgAllType;

//
typedef void (*pCustomSetIfState)(int aIndex,short shType);//设置角色状态
typedef void (*pCustomGetIfState)(int aIndex,int &iUse, short &shType);//获取角色状态
typedef void (*pCustomDataSend)(int aIndex,BYTE *aRecv, int aLen);//发送指定封包
typedef void (*pCustomNpcDataSend)(int aIndex, short shType,BYTE btArg1,BYTE btArg2,BYTE btArg3,BYTE btArg4);//发送NPC交互封包
typedef void (*pCustomDSDataSend)(BYTE *aRecv, int aLen);//发送指定封包
extern pCustomSetIfState	CustomSetIfState;
extern pCustomGetIfState	CustomGetIfState;
extern pCustomDataSend		CustomDataSend;
extern pCustomNpcDataSend	CustomNpcDataSend;
extern pCustomDSDataSend	CustomDSDataSend;
//--------------------------------------------------------------------------------------------------------
_stCusObject * GetObjectStruct(int aIndex);//通过帐号序号获得帐号数据结构体
_stCusObjectAdd * GetObjectStrucAdd(int aIndex);//通过帐号序号获得自定义的帐号数据结构体
BOOL gObjIsConnected(int aIndex);//通过帐号序号检测玩家是否在线
void gOjbSetAttackInc(int aIndex,int Rate);//增加攻击力,Rate是百分比
void gOjbSetAttackDec(int aIndex,int Rate);//减少攻击力,Rate是百分比
void InitConsole();//初始化CMD窗口,用于显示调试信息
void MsgBox(char *szlog, ...);//一个弹窗,注意不要乱用,一使用整个GS就暂停了,一般只有单人测试的时候用用
//用于分隔字符串中空格和制表符
//比如
//SplitStr("/移动地图 123 111",char* out,0) ->out结果就是 /移动地图
//SplitStr("/移动地图 123 111",char* out,1) ->out结果就是 123
//SplitStr("/移动地图 123 111",char* out,2) ->out结果就是 111
void SplitStr(char* arg,char* out,int pos);