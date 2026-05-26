#pragma once
// ----------------------------------------------------------------------------------------------
#include <windows.h>
#include "stdafx.h"

#define ITEM_DATA_UPDATE_250815			//物品结构体升级

//物品结构体
//***此结构体不可以修改!,不能调整成员的顺序,以及自己额外加入新成员!***
#ifdef ITEM_DATA_UPDATE_250815
class CItem // 0x13C
{
public:
	ULONG m_Number; // +0x0(0x4)
	char m_serial; // +0x4(0x1)
	short m_Type; // +0x6(0x2)
	short m_Level; // +0x8(0x2)
	BYTE m_Part; // +0xa(0x1)
	BYTE m_Class; // +0xb(0x1)
	bool m_TwoHand; // +0xc(0x1)
	BYTE m_AttackSpeed; // +0xd(0x1)
	BYTE m_WalkSpeed; // +0xe(0x1)
	WORD m_DamageMin; // +0x10(0x2)
	WORD m_DamageMax; // +0x12(0x2)
	WORD m_SuccessfulBlocking; // +0x14(0x2)
	WORD m_Defense; // +0x16(0x2)
	WORD m_MagicDefense; // +0x18(0x2)
	BYTE m_Speed; // +0x1a(0x1)
	WORD m_DamageMinOrigin; // +0x1c(0x2)
	WORD m_DefenseOrigin; // +0x1e(0x2)
	WORD m_Magic; // +0x20(0x2)
	WORD m_Curse; // +0x22(0x2)
	float m_Durability; // +0x24(0x4)
	WORD m_DurabilitySmall; // +0x28(0x2)
	float m_BaseDurability; // +0x2c(0x4)
	BYTE m_SpecialNum; // +0x30(0x1)
	WORD m_Special[0x10]; // +0x32(0x20)
	float m_SpecialValue[0x10]; // +0x54(0x40)
	WORD m_RequireStrength; // +0x94(0x2)
	WORD m_RequireDexterity; // +0x96(0x2)
	WORD m_RequireEnergy; // +0x98(0x2)
	WORD m_RequireLevel; // +0x9a(0x2)
	WORD m_RequireVitality; // +0x9c(0x2)
	WORD m_RequireLeaderShip; // +0x9e(0x2)
	WORD m_Leadership; // +0xa0(0x2)
	BYTE m_RequireClass[0x7]; // +0xa2(0x7)
	BYTE m_Resistance[0x7]; // +0xa9(0x7)
	int m_Value; // +0xb0(0x4)
	ULONG m_SellMoney; // +0xb4(0x4)
	ULONG m_BuyMoney; // +0xb8(0x4)
	int m_iPShopValue; // +0xbc(0x4)
	bool m_bItemExist; // +0xc0(0x1)
	int m_OldSellMoney; // +0xc4(0x4)
	int m_OldBuyMoney; // +0xc8(0x4)
	BYTE m_Option1; // +0xcc(0x1)
	BYTE m_Option2; // +0xcd(0x1)
	BYTE m_Option3; // +0xce(0x1)
	BYTE m_NewOption; // +0xcf(0x1)
	float m_DurabilityState[0x4]; // +0xd0(0x10)
	float m_CurrentDurabilityState; // +0xe0(0x4)
	BYTE m_SkillChange; // +0xe4(0x1)
	BYTE m_QuestItem; // +0xe5(0x1)
	BYTE m_SetOption; // +0xe6(0x1)
	BYTE m_SetAddStat; // +0xe7(0x1)
	BYTE m_IsValidItem; // +0xe8(0x1)
	BYTE m_SkillResistance[0x7]; // +0xe9(0x7)
	int m_IsLoadPetItemInfo; // +0xf0(0x4)
	int m_PetItem_Level; // +0xf4(0x4)
	int m_PetItem_Exp; // +0xf8(0x4)
	WORD m_JewelOfHarmonyOption; // +0xfc(0x2)
	WORD m_HJOpStrength; // +0xfe(0x2)
	WORD m_HJOpDexterity; // +0x100(0x2)
	BYTE m_ItemOptionEx; // +0x102(0x1)
	BYTE m_BonusSocketOption; // +0x103(0x1)
	BYTE m_SocketOption[0x5]; // +0x104(0x5)
	BYTE m_ImproveDurabilityRate; // +0x109(0x1)
	BYTE m_PeriodItemOption; // +0x10a(0x1)
	long m_ExpireDate; // +0x10c(0x4)
	BYTE m_IsVIP; // +0x110(0x1)
	BYTE m_ShopPeriodItemOption; // +0x111(0x1)
	long m_ShopExpireDate; // +0x114(0x4)
	BYTE m_BindAccount; // +0x118(0x1)
	BYTE m_BindCharacter; // +0x119(0x1)
	BYTE m_BindTransactionCount; // +0x11a(0x1)
	BYTE m_LeftTransactionCount; // +0x11b(0x1)
	BYTE m_ItemSellValueType; // +0x11c(0x1)
	int m_ItemSellValueCnt; // +0x120(0x4)
	BYTE m_btLuckClass; // +0x124(0x1)
	BYTE m_btOpt3Class; // +0x125(0x1)
	BYTE m_btExOptClass[0x6]; // +0x126(0x6)
	BYTE m_btWingCoreType; // +0x12c(0x1)
	BYTE m_btWingCoreLV; // +0x12d(0x1)
	BYTE m_btWingCoreExOpt; // +0x12e(0x1)
	BYTE m_btWingCoreExOptClass[0x6]; // +0x12f(0x6)
	short m_shItemIllusionIndex; // +0x136(0x2)
	short m_shSoulFunsionGroup; // +0x138(0x2)
};
#endif //ITEM_DATA_UPDATE_250815
//item(kor).txt内的物品结构体
struct ITEM_ATTRIBUTE // 0xd0
{
	char Name[0x20]; // +0x0(0x20)
	bool HaveItemInfo; // +0x20(0x1)
	bool TwoHand; // +0x21(0x1)
	WORD Level; // +0x22(0x2)
	BYTE Width; // +0x24(0x1)
	BYTE Height; // +0x25(0x1)
	char Serial; // +0x26(0x1)
	BYTE OptionFlag; // +0x27(0x1)
	BYTE MondownFlag; // +0x28(0x1)
	BYTE AttackSpeed; // +0x29(0x1)
	BYTE WalkSpeed; // +0x2a(0x1)
	WORD DamageMin; // +0x2c(0x2)
	WORD DamageMax; // +0x2e(0x2)
	WORD SuccessfulBlocking; // +0x30(0x2)
	WORD Defense; // +0x32(0x2)
	WORD MagicDefense; // +0x34(0x2)
	BYTE Speed; // +0x36(0x1)
	BYTE Durability; // +0x37(0x1)
	BYTE MagicDurability; // +0x38(0x1)
	BYTE AttackDur; // +0x39(0x1)
	BYTE DefenceDur; // +0x3a(0x1)
	WORD RequireStrength; // +0x3c(0x2)
	WORD RequireDexterity; // +0x3e(0x2)
	WORD RequireEnergy; // +0x40(0x2)
	WORD RequireLevel; // +0x42(0x2)
	WORD Value; // +0x44(0x2)
	BYTE RequireClass[0x7]; // +0x46(0x7)
	BYTE Resistance[0x7]; // +0x4d(0x7)
	WORD RequireVitality; // +0x54(0x2)
	int BuyMoney; // +0x58(0x4)
	int MagicPW; // +0x5c(0x4)
	float RepaireMoneyRate; // +0x60(0x4)
	float AllRepaireMoneyRate; // +0x64(0x4)
	BYTE QuestItem; // +0x68(0x1)
	BYTE SetAttr; // +0x69(0x1)
	BYTE ResistanceType; // +0x6a(0x1)
	int ItemSlot; // +0x6c(0x4)
	int SkillType; // +0x70(0x4)
	int RequireLeadership; // +0x74(0x4)
	int ItemCategory; // +0x78(0x4)
	char ModelPath[0x20]; // +0x7c(0x20)
	char ModelFile[0x20]; // +0x9c(0x20)
	BYTE Dump; // +0xbc(0x1)
	BYTE Transaction; // +0xbd(0x1)
	BYTE PersonalStore; // +0xbe(0x1)
	BYTE StoreWarehouse; // +0xbf(0x1)
	BYTE SellToNPC; // +0xc0(0x1)
	BYTE Repair; // +0xc1(0x1)
	BYTE ItemKindA; // +0xc2(0x1)
	BYTE ItemKindB; // +0xc3(0x1)
	BYTE ItemOverlap; // +0xc4(0x1)
	short ItemOverlapConvertType; // +0xc6(0x2)
	BYTE ItemKindC; // +0xc8(0x1)
	BYTE ResistanceDecDur; // +0xc9(0x1)
	short ItemLuckGroup; // +0xca(0x2)
	short ItemOption3Group; // +0xcc(0x2)
	short ItemExOptGroup; // +0xce(0x2)
};
//附魔的各种属性
//***此结构体不可以修改!,不能调整成员的顺序,以及自己额外加入新成员!***
struct CustomItemBuffer
{
	WORD BlindRate;//黑屏几率
	WORD IceRate;//束缚几率 /冰冻几率
	WORD StunRate;//眩晕几率
	WORD ComboRate;//连击几率
	WORD DoubleAttRate;//双倍攻击几率
	WORD AttackUpPer;//攻击提高百分比
	int  HPUpPer;//血量上限增加百分比
	WORD DefenseUpPer;//防御力增加百分比
	WORD DamgeReduce;//伤害减少百分比
	WORD IgnoreDefenseRate;//无视防御力
	WORD KillMonsterRate;//一击必杀怪物
	WORD KillPVPRate;//一击必杀PVP
	WORD ReflectRate;//反射伤害概率
	WORD InvincibleRate;//无敌概率 5秒
	WORD PhysicalRate;//物理无敌 5秒
	WORD MagicRate;//魔法无敌 5秒
	WORD RecoverHPRate;//恢复生命
	WORD RecoverMagicRate;//恢复魔法
	WORD RecoverAGRate;//恢复AG
	WORD RecoverSDRate;//恢复SD
	WORD AddMixPlusRate;//增加10-15合成概率
	WORD AddMixWingRate;//增加合成2.5D 3D翅膀概率
	WORD AddExItemDropRate;//增加卓越物品掉落
	WORD AddAG;//AG/BP增加上限
	WORD GetMoney;//获得金钱
	WORD AddEXPRate;//获得经验
	WORD UAttackInvisibility;//隐身3秒
	WORD UAttackIncLife;//增加25%生命
	WORD UAttackKillMonster;//怪物立即死亡
	WORD UAttackKillPVP;//玩家理解死亡
	WORD UAttackMonsterHP;//降低10%怪物HP
	WORD UAttackPVPHP;//降低10%玩家PVP
	WORD ReflectAllRate;//反弹全部伤害
	int  AddAttack;//增加攻击力(数值)
	int  AddDefense;//增加防御力(数值)
	int  AddLife;//增加生命(数值)
	WORD DecCritical;//降低幸运一击
	WORD DecExcellent;//降低卓越一击
	WORD DecDoubleDamage;//降低双倍概率
	WORD DecIgnoreDef;//降低无视防御
	WORD AddComboDamage;//增加连击伤害		-17/09/18
	WORD AddCobmoDistance;//增加连击范围	-17/09/18
	WORD AddInterruptRate;//增加弯腰概率	-17/10/20
	WORD AttackUpPerMonster;//对怪物增加伤害
	WORD DamgeReduceMonster;//吸收怪物伤害
	WORD AttackUpPerPVP;//对人增加伤害
	DWORD AttackUpPerPVPValue;//对人增加伤害(数值)
	WORD DamgeReducePVP;//吸收人伤害
	WORD m_Resistance_Stun;//抵抗眩晕
	WORD m_Resistance_SD;//抵抗双倍
	WORD AddExcelentDamageRate;//卓越一击
	WORD AddCriticalDamageRate;//幸运一击
	WORD IgnoreSDRate;//无视SD
	WORD TripleAttRate;//三倍伤害概率
	WORD DecTripleDamage;//降低三倍概率
	WORD AddSpeed;// 新增加 [5/10/2024 Hugo]
};

//技能结构体
//***此结构体不可以修改!,不能调整成员的顺序,以及自己额外加入新成员!***
class CMagicInf // 0x18
{
public:
    CMagicInf();
	virtual ~CMagicInf();

public:
    BYTE m_Level; // +0x4(0x1)
    int m_Skill; // +0x8(0x4)
    int m_DamageMin; // +0xc(0x4)
    int m_DamageMax; // +0x10(0x4)
    BYTE m_bPass; // +0x14(0x1)
};
struct tagInterfaceState
{
	DWORD use	: 2;
	DWORD state : 4;
	DWORD type	: 10;

};
struct PMSG_CHATDATA
{
	BYTE c; //0
	BYTE size; //1
	BYTE headcode; //2	
	char chatid[10];	//	3
	char chatmsg[60];	//	D
};
//角色数据结构体
//***此结构体不可以修改!,不能调整成员的顺序,以及自己额外加入新成员!***
//***此结构体内成员全部都是指针,所以只要是int WORD DWORD BOOL short float 等整数/浮点数类型的成员,如果要获得具体数值必须要使用指针(*)符号***
struct _stCusObject
{
	int		*m_Index; // 帐号/角色的序号
    int		*Connected; // 帐号的连接状态
	WORD	*Type; // 种类,1是玩家 2是NPC 3是怪物
	char	*AccountID;//帐号,记得最多10个字符,第11个是空,切记只读取不要修改
	char	*Name;//角色/怪物的名字,记得最多10个字符,第11个是空,切记只读取不要修改
	WORD	*Class;//对于玩家是区分职业-对于怪物NPC就是怪物编号
	short	*Level;//普通等级
	short	*MLevel; // 大师等级
	char	*m_PK_Count; //杀人数
    char	*m_PK_Level; //3是白名 4是无赖 5是恶人 6是魔头
    int		*m_PK_Time; //每满3600减少一个杀人数(m_PK_Count),杀死怪物,怪物等级/2就是增加数目,同时每秒挂机也加1

	BOOL	*OffLine; //是否在离线挂机中,TRUE在挂机,FALSE不在挂机
	int		*LevelUpPoint; //剩余点数
	short	*Strength; //力量属性点
    short	*Dexterity; //敏捷属性点
    short	*Vitality; //体力属性点
    short	*Energy; //智力属性点
	WORD	*Leadership;//统率舒心点
    float	*Life; //当前生命值
    float	*MaxLife; //总生命数值 = MaxLife+AddLife 此数值不能修改,只能读取使用,如果要增加生命请修改AddLife
	int		*AddLife;
	BYTE	*MapNumber; //地图编号
	short	*X; //地图X
    short	*Y; //地图Y
	int		*m_AttackDamageMin;//怪物的攻击力
	int		*m_AttackDamageMax;//怪物的攻击力
	int		*m_MagicDamageMin;//最小魔法攻击
	int		*m_MagicDamageMax;//最大魔法攻击
	int		*m_AttackDamageMaxLeft;//最小左手攻击
	int		*m_AttackDamageMinLeft;//最大左手攻击
	int		*m_AttackDamageMaxRight;//最小右手攻击
	int		*m_AttackDamageMinRight;//最大右手攻击
	int		*m_iSummonerBookSpellDamageMin;//只有召唤会使用-攻击力
	int		*m_iSummonerBookSpellDamageMax;//只有召唤会使用-攻击力
	int		*m_Defense;//防御力
	int		*m_SuccessfulBlocking;//防御成功率(玩家打怪物,怪物打玩家使用)(PVP无效)
	CItem	*pInventory; //背包
	DWORD    pInventoryAddress;//背包指向GS内中的地址
	CustomItemBuffer *m_CustomItemBuffer;//附魔属性
	float	*Mana;//当前魔法值
	float	*MaxMana;//总魔法数值 = MaxMana+AddMana 此数值不能修改,只能读取使用,如果要增加魔法请修改AddMana
	int		*AddMana;
	int		*BP;//当前AG
	int		*MaxBP;//总AG数值 = MaxBP+AddBP 此数值不能修改,只能读取使用,如果要增加AG请修改AddBP
	int		*AddBP;
	char	*CloseCount;//2021-06-03日更新
	char	*CloseType;//0是关闭客户端 1是返回到角色界面 2是返回选线界面 CloseCount设置1~5就是倒数1到5秒
	tagInterfaceState *m_IfState;//一般交易 合成 使用NPC的时候 m_IfState->use 大于0 m_IfState->type 根据不同的种类设置不同的数值,一般交易时 m_IfState->type = 1;
	int		*GuildNumber;//战盟编号
	char	*GuildName;//战盟名称 长度11
	int		*PartyNumber;//组队编号 -1是没有组队	//22-01-23日更新,请使用此日期之后的GS
	bool	*m_bPShopOpen;//个人商店是否开启  [5/30/2023 更新]
	int		*DBNumber;	//memb_info里面的memb_guid字段的数值,很多表里都用到,代表账号的唯一编号
};
// 扔出物品协议格式 [5/30/2023 Administrator]
struct PMSG_ITEMTHROW
{
	PBMSG_HEAD h;
	BYTE px;	// 3
	BYTE py;	// 4
	BYTE Ipos;	// 5
};
//用于自己额外加的数据结构体
//*此结构体可以自己添加新的成员结构
struct _stCusObjectAdd
{
	DWORD	m_OnlineTick;//用于记录玩家的系统时间 单位是毫秒
	int		m_OnlineRewardCnt;//在线奖励的数量

	void Clear()//初始化
	{
		this->m_OnlineTick = ::GetTickCount();//获得当前系统的启动时间 单位是毫秒
		this->m_OnlineRewardCnt = 0;
	};
};
//游戏的一些数据,启动时候GS传递过来
//一般普通线上限有12000个数量
//0~10399是怪物的范围
//10400~10999是召唤物的范围
//11000~11999是玩家的范围
struct _stCusGame
{
	int		m_ObjMax;//怪物+召唤物+玩家最大数量
	int		m_ObjMaxUser;//玩家最大数量
	int		m_ObjMaxMonster;//怪物最大数量
	int		m_ObjMaxCallMonster;//最大召唤怪物数量
	int		m_ObjUserStartIndex;//玩家的起始编号
	DWORD	m_CusObjectAttribute;//
	DWORD	m_CusObjectSize;//
};

//用于读取配置文档(CustomDeveloperMode.ini)后数据的保存
struct GameData
{
	int		m_OpenKillCntSet;
	int		m_GetKillCntSet;
	//
	int		m_OpenOnlineReward;
	int		m_OnlineRewardType;
	int		m_OnlineRewardCnt;
	int		m_OnlineRewardTime;
	int		m_OnlineRewardMinLv;
	//
	char	strJFName[11];
	char	strYBName[11];
};

