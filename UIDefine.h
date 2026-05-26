#pragma once

//这些define 不要改数值,改了就要出问题
#define ID_UICEDIT				0x0001
#define MAX_TEXT_LENGTH			255
#define RT3_SORT_LEFT			1				
#define RT3_SORT_LEFT_CLIP		2		
#define RT3_SORT_CENTER			3			
#define RT3_SORT_RIGHT			4			
#define IME_CONVERSIONMODE		1
#define IME_SENTENCEMODE		2
#define MAX_BITMAP_FILE_NAME	256
#define BITMAP_UNKNOWN			30000
#define SOUND_CLICK01			25
#define MAX_CLASS				7

inline DWORD _ARGB(BYTE a, BYTE r, BYTE g, BYTE b) { return (a << 24) + (b << 16) + (g << 8) + (r); }
inline DWORD RGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { return (r)+(g<<8)+(b<<16)+(a<<24); }
#define Color4f(r, g, b, o)			((o << 24) + (b << 16) + (g << 8) + r)

enum CLASS_TYPE
{
	// 初始职业
	CLASS_WIZARD = 0,//法师
	CLASS_KNIGHT,	//战士
	CLASS_ELF,
	CLASS_DARK,
	CLASS_DARK_LORD,
	CLASS_SUMMONER,
	CLASS_RAGEFIGHTER,
	CLASS_BASE_MAX = CLASS_RAGEFIGHTER,

	// 2转职业
	CLASS_SOULMASTER,
	CLASS_BLADEKNIGHT,
	CLASS_MUSEELF,
	CLASS_BLOODYSUMMONER,

	// 3转职业
	CLASS_GRANDMASTER,
	CLASS_BLADEMASTER,
	CLASS_HIGHELF,
	CLASS_DUELMASTER,
	CLASS_LORDEMPEROR,
	CLASS_DIMENSIONMASTER,
	CLASS_TEMPLENIGHT,
};


enum INTERFACE_LIST
{
	INTERFACE_BEGIN = 0, // 0x00000000
	INTERFACE_FRIEND = 1, // 0x00000001
	INTERFACE_MOVEMAP = 2, // 0x00000002
	INTERFACE_PARTY = 3, // 0x00000003
	INTERFACE_MYQUEST = 4, // 0x00000004
	INTERFACE_NPCQUEST = 5, // 0x00000005
	INTERFACE_GUILDINFO = 6, // 0x00000006
	INTERFACE_TRADE = 7, // 0x00000007
	INTERFACE_STORAGE = 8, // 0x00000008
	INTERFACE_MIXINVENTORY = 9, // 0x00000009
	INTERFACE_COMMAND = 10, // 0x0000000A
	INTERFACE_PET = 11, // 0x0000000B
	INTERFACE_NPCSHOP = 12, // 0x0000000C
	INTERFACE_INVENTORY = 13, // 0x0000000D
	INTERFACE_MYSHOP_INVENTORY = 14, // 0x0000000E
	INTERFACE_PURCHASESHOP_INVENTORY = 15, // 0x0000000F
	INTERFACE_CHARACTER = 16, // 0x00000010
	INTERFACE_NPCBREEDER = 17, // 0x00000011
	INTERFACE_SERVERDIVISION = 18, // 0x00000012
	INTERFACE_DEVILSQUARE = 19, // 0x00000013
	INTERFACE_BLOODCASTLE = 20, // 0x00000014
	INTERFACE_NPCGUILDMASTER = 21, // 0x00000015
	INTERFACE_GUARDSMAN = 22, // 0x00000016
	INTERFACE_SENATUS = 23, // 0x00000017
	INTERFACE_GATEKEEPER = 24, // 0x00000018
	INTERFACE_GATESWITCH = 25, // 0x00000019
	INTERFACE_CATAPULT = 26, // 0x0000001A
	INTERFACE_REFINERY = 27, // 0x0000001B
	INTERFACE_REFINERYINFO = 28, // 0x0000001C
	INTERFACE_KANTURU2ND_ENTERNPC = 29, // 0x0000001D
	INTERFACE_CURSEDTEMPLE_NPC = 30, // 0x0000001E
	INTERFACE_CURSEDTEMPLE_GAMESYSTEM = 31, // 0x0000001F
	INTERFACE_CURSEDTEMPLE_RESULT = 32, // 0x00000020
	INTERFACE_CHATINPUTBOX = 33, // 0x00000021
	INTERFACE_WINDOW_MENU = 34, // 0x00000022
	INTERFACE_OPTION = 35, // 0x00000023
	INTERFACE_HELP = 36, // 0x00000024
	INTERFACE_ITEM_EXPLANATION = 37, // 0x00000025
	INTERFACE_SETITEM_EXPLANATION = 38, // 0x00000026
	INTERFACE_QUICK_COMMAND = 39, // 0x00000027
	INTERFACE_KANTURU_INFO = 40, // 0x00000028
	INTERFACE_CHATLOGWINDOW = 41, // 0x00000029
	INTERFACE_PARTY_INFO_WINDOW = 42, // 0x0000002A
	INTERFACE_BLOODCASTLE_TIME = 43, // 0x0000002B
	INTERFACE_CHAOSCASTLE_TIME = 44, // 0x0000002C
	INTERFACE_BATTLE_SOCCER_SCORE = 45, // 0x0000002D
	INTERFACE_SLIDEWINDOW = 46, // 0x0000002E
	INTERFACE_HERO_POSITION_INFO = 47, // 0x0000002F
	INTERFACE_MESSAGEBOX = 48, // 0x00000030
	INTERFACE_DUEL_WINDOW = 49, // 0x00000031
	INTERFACE_CRYWOLF = 50, // 0x00000032
	INTERFACE_NAME_WINDOW = 51, // 0x00000033
	INTERFACE_SIEGEWARFARE = 52, // 0x00000034
	INTERFACE_MAINFRAME = 53, // 0x00000035
	INTERFACE_SKILL_LIST = 54, // 0x00000036
	INTERFACE_ITEM_ENDURANCE_INFO = 55, // 0x00000037
	INTERFACE_BUFF_WINDOW = 56, // 0x00000038
	INTERFACE_MASTER_SKILL_TREE = 57, // 0x00000039
	INTERFACE_GOLD_BOWMAN = 58, // 0x0000003A
	INTERFACE_LUCKYCOIN_REGISTRATION = 59, // 0x0000003B
	INTERFACE_EXCHANGE_LUCKYCOIN = 60, // 0x0000003C
	INTERFACE_DUELWATCH = 61, // 0x0000003D
	INTERFACE_DUELWATCH_MAINFRAME = 62, // 0x0000003E
	INTERFACE_DUELWATCH_USERLIST = 63, // 0x0000003F
	INTERFACE_INGAMESHOP = 64, // 0x00000040
	INTERFACE_DOPPELGANGER_NPC = 65, // 0x00000041
	INTERFACE_DOPPELGANGER_FRAME = 66, // 0x00000042
	INTERFACE_QUEST_PROGRESS = 67, // 0x00000043
	INTERFACE_QUEST_PROGRESS_ETC = 68, // 0x00000044
	INTERFACE_EMPIREGUARDIAN_NPC = 69, // 0x00000045
	INTERFACE_EMPIREGUARDIAN_TIMER = 70, // 0x00000046
	INTERFACE_MINI_MAP = 71, // 0x00000047
	INTERFACE_NPC_DIALOGUE = 72, // 0x00000048
	INTERFACE_GENSRANKING = 73, // 0x00000049
	INTERFACE_UNITEDMARKETPLACE_NPC_JULIA = 74, // 0x0000004A
	INTERFACE_LUCKYITEMWND = 75, // 0x0000004B
	INTERFACE_INVENEXPANSION = 76, // 0x0000004C
	INTERFACE_STORAGEEXPANSION = 77, // 0x0000004D
	INTERFACE_MACRO_MAIN = 78, // 0x0000004E
	INTERFACE_MACRO_SUB = 79, // 0x0000004F
	INTERFACE_MACRO_GAUGE_BAR = 80, // 0x00000050
	INTERFACE_VIP_SYSTEM = 81, // 0x00000051
	INTERFACE_MIXFACTORYMAIN = 82, // 0x00000052
	INTERFACE_TT_EVENT_MAIN = 83, // 0x00000053
	INTERFACE_TT_EVENT_TIMER = 84, // 0x00000054
	INTERFACE_LOGO_SELECT_MAIN = 85, // 0x00000055
	INTERFACE_STORAGE_BOX_MAIN = 86, // 0x00000056
	INTERFACE_ONLINE_SYSTEM_MAIN = 87, // 0x00000057
	INTERFACE_AHSYSTEM_MAIN = 88, // 0x00000058
	INTERFACE_AHSYSTEM_SALE_MAIN = 89, // 0x00000059
	INTERFACE_VIEW_INFO_MAIN = 90, // 0x0000005A
	INTERFACE_ACTIVITY_FRAME= 91, // 0x0000005B 活动窗口
	//
	INTERFACE_CUSTOM_UI_BEGIN = 120,//(只能使用开始和结束以及之间的ID,从120~129共10个)
	//自己增加的UI在这个范围内加,不要加到别的地方去
	INTERFACE_CUSTOM_UI_TEST1 = INTERFACE_CUSTOM_UI_BEGIN,//测试UI(1)
	INTERFACE_CUSTOM_UI_END = INTERFACE_CUSTOM_UI_BEGIN+9, // 自定义UI结束
	//
	INTERFACE_HOTKEY = 112, // 0x00000070
	INTERFACE_3DRENDERING_CAMERA_BEGIN = 113, // 0x00000071
	INTERFACE_3DRENDERING_CAMERA_END = 163, // 0x000000A3
	INTERFACE_ITEM_TOOLTIP = 164, // 0x000000A4
	INTERFACE_END = 165, // 0x000000A5
};
enum ENUM_BITMAP_DATA
{
	BITMAP_CUSTOM_BEGIN			= 32800,//开发者自定义开始
	BITMAP_VIP_LOGO_TEST		= BITMAP_CUSTOM_BEGIN,//动态图片测试
	BITMAP_CUSTOM_END			= 32999,//开发者自定义结束,请在这个范围内加,一共最多200张图片,图片最大1024x1024,大小不能太大
};
enum ENUM_NPCTALK_RESULT
{
	ENUM_NPCTALK_CUSTOM_BEGIN		= 120,		//开发者自定义开始
	ENUM_NPCTALK_CUSTOM_TEST1		= ENUM_NPCTALK_CUSTOM_BEGIN,//测试UI(1)
	ENUM_NPCTALK_CUSTOM_END			= 139,		//开发者自定义结束
};
enum MESSAGE_TYPE
{
	MSGBOX_COMMON_TYPE_OK,			//弹窗(确认)
	MSGBOX_COMMON_TYPE_OKCANCEL,	//弹窗(确认+取消)
};
enum MESSAGE_TEXT_TYPE
{
	MSGBOX_FONT_NORMAL,//弹窗字体-普通
	MSGBOX_FONT_BOLD,//弹窗字体-加粗
};
//颜色
enum ColorMacro
{
	eShinyGreen		= Color4f(172, 255, 56, 255),
	eGold			= Color4f(255, 189, 25, 255),
	eWhite			= Color4f(255, 255, 255, 255),
	eWhite180		= Color4f(255, 255, 255, 180),
	eOrange			= Color4f(255, 105, 25, 255),
	eGray100		= Color4f(50, 50, 50, 100),
	eGray150		= Color4f(50, 50, 50, 150),
	eBlowPink		= Color4f(220, 20, 60, 255),
	eRed			= Color4f(225, 0, 0, 255),
	eExcellent		= Color4f(0, 225, 139, 255),
	eAncient		= Color4f(36, 242, 252, 255),
	eSocket			= Color4f(153, 102, 204, 255),
	eBlue			= Color4f(0, 100, 200, 255),	//Color4f(0, 100, 200, 255)
	eYellow			= Color4f(255, 255, 0, 255),
	eBrown			= Color4f(69, 39, 18, 255),
	eBlack			= Color4f(0, 0, 0, 255),	
};
//////////////////////////////////////////////////////////////////////////
namespace unicode
{
	typedef char			t_char;
	typedef std::string		t_string;
	inline char* _strcpy(char* strDestination, const char* strSource)
	{ return strcpy(strDestination, strSource); }
	inline char* _strncpy(char* strDest, const char* strSource, size_t count)
	{ return strncpy(strDest, strSource, count); }
	inline char* _strtok(char* strToken, const char* strDelimit)
	{ return strtok(strToken, strDelimit); }
	inline size_t  __cdecl _strlen(const char* szText)
	{ return strlen(szText); }
	inline int _strcmp(const char *string1, const char *string2)
	{ return strcmp(string1, string2); }
	inline char* _strstr(const char* string, const char* strCharSet)
	{ return const_cast<char*>(strstr(string, strCharSet)); }

	inline int _sprintf(char* buffer, const char* format, ...)
	{ 	
		va_list	pArguments;
		va_start(pArguments, format);
		vsprintf(buffer, format, pArguments);
		va_end(pArguments);

		return strlen(buffer);
	}

	//////////////////////////////////////////////////////////////////////////
	// WIN32 API
	inline BOOL _GetTextExtentPoint(HDC hdc, LPCSTR lpString, int cbString, LPSIZE lpSize)
	{ return GetTextExtentPointA(hdc, lpString, cbString, lpSize); }
	inline BOOL _GetTextExtentPoint32(HDC hdc, LPCSTR lpString, int cbString, LPSIZE lpSize)
	{ return GetTextExtentPoint32A(hdc, lpString, cbString, lpSize); }
	inline BOOL _TextOut(HDC hdc, int nXStart, int nYStart, LPCSTR lpString, int cbString)
	{ return TextOutA(hdc, nXStart, nYStart, lpString, cbString); }
}
// 这个结构体不能修改 [3/22/2026 Hugo]
#pragma pack(push, 1)//结构体对齐
struct BITMAP_t // 0x122
{
public:
	DWORD BitmapIndex; // +0x0(0x4)
	char FileName[MAX_BITMAP_FILE_NAME]; // +0x4(0x100)
	float Width; // +0x104(0x4)
	float Height; // +0x108(0x4)
	int iImageWidth; // +0x10c(0x4)
	int iImageHeight; // +0x110(0x4)
	char Components; // +0x114(0x1)
	DWORD TextureNumber; // +0x115(0x4)
	BYTE Ref; // +0x119(0x1)
	BYTE* Buffer; // +0x11a(0x4)
private:
	ULONG dwCallCount; // +0x11e(0x4)
};
#pragma pack(pop)

#define MAX_ITEM_INDEX     512
#define MAKE_ITEMNUM(ITYPE, IINDEX)			((ITYPE*MAX_ITEM_INDEX)+IINDEX)

#define MAX_EQUIPMENT						(12+4)
#define	MAX_ITEMDBBYTE						(16+9)	
#define ILLUSION_JEWEL_ID					MAKE_ITEMNUM(16,400)			//幻化宝石ID
#define PACKET_ITEM_LENGTH  20				//未来可能会升级到21个BYTE

enum eITEM_CATEGORY
{			
	eITEM_CATEGORY_NONE					= 0,		//0其他道具
	eITEM_CATEGORY_NORMAL				= 1,		//1正常道具(卓越)
	eITEM_CATEGORY_SOCKET				= 2,		//2镶嵌道具
	eITEM_CATEGORY_380ITEM				= 3,		//3道具380
	eITEM_CATEGORY_LUCKY				= 4,		//4幸运道具(包含了13大类中的幸运兑换票)
	eITEM_CATEGORY_JUMPING				= 5,		//5JUMP道具(XX-J道具)
	eITEM_CATEGORY_ABSOLUTE				= 6,		//6大天使道具
	eITEM_CATEGORY_CHAOS				= 7,		//7玛雅道具 -S9就到这
	eITEM_CATEGORY_ABSOLUTE_2ND			= 8,		//8祝福大天使道具
};
//0普通 1武器 2项链 3护甲 4戒指 5守护 6翅膀 7状态 8元素属性道具 9宝石 10技能道具 11事件背包道具 12宠物道具
enum eITEM_KIND_A
{
	eITEM_GROUP_NONE					= 0,		//其他
	eITEM_GROUP_WEAPON					= 1,		//防具
	eITEM_GROUP_NECKLACE				= 2,		//项链
	eITEM_GROUP_ARMOR					= 3,		//防具
	eITEM_GROUP_RING					= 4,		//戒指
	eITEM_GROUP_PET						= 5,		//宠物
	eITEM_GROUP_WING					= 6,		//翅膀
	eITEM_GROUP_BUFF					= 7,		//buff物品
	eITEM_GROUP_ATTRIBUTE				= 8,		//元素道具
	eITEM_GROUP_GEM						= 9,		//宝石
	eITEM_GROUP_SKILL					= 10,		//技能
	eITEM_GROUP_EVENT_ITEM				= 11,		//事件物品
	eITEM_GROUP_NEW_PET					= 12,		//新宠物道具-S9就到这
	eITEM_GROUP_EVOLUTION_MONSTER		= 13,		//进化怪物
	eITEM_GROUP_TIER_WEAPON				= 14,		//进阶武器
	eITEM_GROUP_TIER_ARMOR				= 15,		//进阶防具
	eITEM_GROUP_TIER_NECKLACE			= 16,		//进阶项链
	eITEM_GROUP_TIER_RING				= 17,		//进阶戒指
	eITEM_GROUP_EARRING					= 19,		//耳环
	eITEM_GROUP_HALO					= 20,		// 光环
};
//ItemKind B    0普通 1战士剑类 2魔剑剑类 3格斗拳套 4斧类武器 5 槌类武器 6权杖武器 7长矛武器 8弓箭武器 9弩箭武器 10弓箭 11弩箭 12法师法杖 13召唤法杖 14召唤书籍 15盾牌 16头盔
//              17铠甲 18护腿 19手套 20鞋子 21翅膀合成符 22小翅膀 23翅膀1代 24翅膀2代 25翅膀3代 26王者披风 27武者披风 28怪物翅膀(2.5D) 29项链(物理) 30项链(魔法) 31戒指 
//              32变身戒指(事件) 33变身戒指(普通) 34X店项链 35X店戒指 36魔法书(法师魔剑) 37羊皮纸(召唤格斗) 38技能石(战士弓箭魔剑) 39技能卷轴(圣导) 40荧之石 41光之石
//              42荧光宝石 43元素卷轴 44元素之魂 45守护(可以穿戴) 46(空) 47背包用道具 48X店卷轴 49X店圣水 50X店药水 51药水 52樱花箱子 53事件入场券 54兑换票 55任务道具
//              56普通宝石 57组合打包宝石 58再生原石 59进化宝石 60赤色最强者翅膀 61(空) 62善恶的翅膀 63宠物 64宠物(坐骑) 65(空) 66(空) 67宠物交换道具
enum eITEM_KIND_B
{
	eITEM_TYPE_NONE						= 0,		// 其他
	eITEM_TYPE_KNIGHT_SWORD				= 1,		// 战士武器
	eITEM_TYPE_MAGIC_SWORD 				= 2,		// 魔剑武器
	elTEM_TYPE_GLOVE 					= 3,		// 格斗拳套
	eITEM_TYPE_AXE 						= 4,		// 斧类武器
	eITEM_TYPE_MACE 					= 5,		// 槌类武器
	eITEM_TYPE_SCEPTER 					= 6,		// 权杖武器
	eITEM_TYPE_SPEAR 					= 7,		// 长矛武器
	eITEM_TYPE_ARC_BOW 					= 8,		// 弓箭武器
	eITEM_TYPE_CROSS_BOW 				= 9,		// 弩箭武器
	eITEM_TYPE_ARC_ARROW 				= 10,		// 弓箭
	eITEM_TYPE_CROSS_ARROW 				= 11,		// 弩箭
	eITEM_TYPE_WIZARD_STAFF 			= 12,		// 法师法杖
	eITEM_TYPE_MAGIC_STICK 				= 13,		// 召唤法杖
	eITEM_TYPE_MAGIC_BOOK 				= 14,		// 召唤书籍
	eITEM_TYPE_SHIELD 					= 15,		// 盾牌
	eITEM_TYPE_HELM 					= 16,		// 头盔
	eITEM_TYPE_ARMOR 					= 17,		// 铠甲
	eITEM_TYPE_PANTS 					= 18,		// 护腿
	eITEM_TYPE_GLOVES 					= 19,		// 手套
	eITEM_TYPE_BOOTS 					= 20,		// 鞋子
	eITEM_TYPE_WING_CHARM 				= 21,		// 翅膀合成符
	eITEM_TYPE_PERIOD_WING 				= 22,		// 小翅膀
	eITEM_TYPE_1ST_WING 				= 23,		// 翅膀1代
	eITEM_TYPE_2ND_WING 				= 24,		// 翅膀2代
	eITEM_TYPE_3RD_WING 				= 25,		// 翅膀3代
	eITEM_TYPE_CAPE_OF_LOAD 			= 26,		// 圣道披风1D
	eITEM_TYPE_CAPE_OF_FITER 			= 27,		// 格斗披风1D
	eITEM_TYPE_MONSTER_WING 			= 28,		// 怪物翅膀(2.5D)
	eITEM_TYPE_ATTACK_NECKLACE 			= 29,		// 项链(物理)
	eITEM_TYPE_MAGIC_NECKLACE			= 30,		// 项链(魔法)
	eITEM_TYPE_NOMAL_RING				= 31,		// 戒指
	eITEM_TYPE_TRANSFORM_RING_A			= 32,		// 变身戒指(事件)
	eITEM_TYPE_TRANSFORM_RING_B			= 33,		// 变身戒指(普通)
	eITEM_TYPE_BLUE_NECKLACE 			= 34,		// X店项链
	eITEM_TYPE_BLUEL_RING 				= 35,		// X店戒指
	eITEM_TYPE_SKILL_MAGIC_BOOK			= 36,		// 魔法书(法师魔剑)
	eITEM_TYPE_SKILL_PARCHMENT			= 37,		// 羊皮纸(召唤格斗)
	eITEM_TYPE_SKILL_ORB 				= 38,		// 技能石(战士弓箭魔剑)
	eITEM_TYPE_SKILL_SCROLL				= 39,		// 技能卷轴(圣导)
	eITEM_TYPE_SEED 					= 40,		// 荧之石
	eITEM_TYPE_SPHERE 					= 41,		// 光之石
	eITEM_TYPE_SEED_SPHERE 				= 42,		// 荧光宝石
	eITEM_TYPE_PENTAGRAM 				= 43,		// 元素卷轴
	eITEM_TYPE_ELEMENTAL_JEWEL 			= 44,		// 元素之魂
	eITEM_TYPE_NORMAL_PET 				= 45,		// 守护(可以穿戴)
	eITEM_TYPE_RIDING_ITEM 				= 46,		// 坐骑物品
	eITEM_TYPE_INVEN_ITEM 				= 47,		// 背包物品
	eITEM_TYPE_BUFF_SCROLL 				= 48,		// X店卷轴
	eITEM_TYPE_STATUS_SECRET_ITEM 		= 49,		// X店圣水
	eITEM_TYPE_VITAL_SECRET_ITEM 		= 50,		// X店药水
	eITEM_TYPE_POTION 					= 51,		// 药水
	eITEM_TYPE_X_MAS_EVENT_BOX			= 52,		// 樱花箱子 圣诞道具
	eITEM_TYPE_EVENT_MAP_TICKET			= 53,		// 事件入场券
	eITEM_TYPE_LUCKY_ITEM_TICKET		= 54,		// 幸运物品兑换票
	eITEM_TYPE_QUEST_ITEM				= 55,		// 任务道具
	eITEM_TYPE_GEM_NOMAL				= 56,		// 普通宝石
	eITEM_TYPE_GEM_BUNDLE				= 57,		// 组合打包宝石
	eITEM_TYPE_GEMSTONE					= 58,		// 再生原石
	eITEM_TYPE_SMELT_STONE				= 59,		// 进化宝石
	// 60 赤色最强者翅膀
	// 61
	// 62 善恶的翅膀
	eITEM_TYPE_NORMAL_TYPE_PET			= 63,		// 宠物
	eITEM_TYPE_RIDE_TYPE_PET 			= 64,		// 宠物(坐骑)
	eITEM_TYPE_COSTUME_TYPE_PET			= 65,		// 服装宠物(空)
	eITEM_TYPE_TRANSFORM_TYPE_PET		= 66,		// 变换宠物(空)
	eITEM_TYPE_MUUN_EXCHANGE_ITEM		= 67,		// 宠物交换道具
	eITEM_TYPE_SUMMON_EVENT				= 68,		// 44	-S12开始
	eITEM_TYPE_BATTLECORE_REWARD		= 69,		// 45
	eITEM_TYPE_PENTAGRAM_SLOT_OPENNER	= 70,		// 46
	eITEM_TYPE_THROW_ITEM				= 71,		// 可扔出道具
	eITEM_TYPE_OPEN_INVENTORY			= 72,		// 48
	eITEM_TYPE_REWARD_BOX_ITEM_TYPE		= 71,		// 47
	eITEM_TYPE_QUIVER					= 75,		// 4B
	eITEM_TYPE_EARRING					= 77,		// 耳环
	eITEM_TYPE_MAGICWAND				= 78,		// 魔棒 
	eITEM_TYPE_GEM_CUSTOM				= 100,		// 自定义宝石
	eITEM_TYPE_RCLICKITEM_CUSTOM		= 101,		// 自定义右击物品
	eITEM_TYPE_CUSTOM_WING_4D			= 102,		// 自定义翅膀4D
	eITEM_TYPE_CUSTOM_WING_5D			= 103,		// 自定义翅膀5D
	eITEM_TYPE_CUSTOM_WING_6D			= 104,		// 自定义翅膀6D
	eITEM_TYPE_CUSTOM_WING_CORE			= 105,		// 自定义翅膀核心
	eITEM_TYPE_HALO						= 106,		// 光环1
	eITEM_TYPE_GEM_ILLUSION				= 107,		// 幻化宝珠
	eITEM_TYPE_HALO_2RD					= 108,		// 光环2,光环1使用翅膀的位置而且会随着角色变化模型会产生角度的变化  光环2纯粹和之前的旗帜一样
};
enum eITEM_KIND_C
{
	eITEM_KINDC_NONE					= -1,
	eITEM_KINDC_CLICKITEM				= 0,		//可以点击的宝石	
	eITEM_KINDC_RCLICKITEM				= 1,		//可以右键使用的物品
	eITEM_KINDC_THROW_ITEM				= 2,		//可以扔出获得物品的道具(比如宝箱)
};
//Item.bmd数据的结构体.不可修改
class CItemScriptData // 0x284
{
public:
	ULONG m_dwKey; // +0x0(0x4)
	WORD m_wType; // +0x4(0x2)
	WORD m_wIndex; // +0x6(0x2)
	char m_szItemModelPathname[0x104]; // +0x8(0x104)
	char m_szItemModelFilename[0x104]; // +0x10c(0x104)
	char m_szItemName[0x1e]; // +0x210(0x1e)
	BYTE m_byItemKindA; // +0x22e(0x1)
	BYTE m_byItemKindB; // +0x22f(0x1)
	BYTE m_byItemKindC; // +0x230(0x1)
	BYTE m_byItemCategory; // +0x231(0x1)
	bool m_bTwoHand; // +0x232(0x1)
	WORD m_wLevel; // +0x234(0x2)
	BYTE m_byItemSlot; // +0x236(0x1)
	WORD m_wSkillIndex; // +0x238(0x2)
	BYTE m_byWidth; // +0x23a(0x1)
	BYTE m_byHeight; // +0x23b(0x1)
	WORD m_byDamageMin; // +0x23c(0x2)
	WORD m_byDamageMax; // +0x23e(0x2)
	WORD m_bySuccessfulBlocking; // +0x240(0x2)
	WORD m_byDefense; // +0x242(0x2)
	WORD m_byMagicDefense; // +0x244(0x2)
	BYTE m_byWeaponSpeed; // +0x246(0x1)
	BYTE m_byWalkSpeed; // +0x247(0x1)
	BYTE m_byDurability; // +0x248(0x1)
	BYTE m_byMagicDur; // +0x249(0x1)
	WORD m_byMagicPower; // +0x24a(0x2)
	WORD m_wRequireStrength; // +0x24c(0x2)
	WORD m_wRequireDexterity; // +0x24e(0x2)
	WORD m_wRequireEnergy; // +0x250(0x2)
	WORD m_wRequireVitality; // +0x252(0x2)
	WORD m_wRequireCharisma; // +0x254(0x2)
	WORD m_wRequireLevel; // +0x256(0x2)
	BYTE m_byValue; // +0x258(0x1)
	int m_iZen; // +0x25c(0x4)
	BYTE m_byAttType; // +0x260(0x1)
	BYTE m_byRequireClass[0x7]; // +0x261(0x7)
	BYTE m_byResistance[0x7]; // +0x268(0x7)
	bool m_bDrop; // +0x26f(0x1)
	bool m_bTrade; // +0x270(0x1)
	bool m_bOpenShop; // +0x271(0x1)
	bool m_bStorage; // +0x272(0x1)
	bool m_bSell; // +0x273(0x1)
	bool m_bHighValue; // +0x274(0x1)
	bool m_bRepair; // +0x275(0x1)
	BYTE m_byItemOverlap; // +0x276(0x1)
	short m_stItemOverlapConvertType; // +0x278(0x2)
	BYTE m_byResistanceDecDur; // +0x27a(0x1)
	short m_stItemLuckGroup; // +0x27c(0x2)
	short m_stItemOption3Group; // +0x27e(0x2)
	short m_stItemExOptGroup; // +0x280(0x2)
};
//不可修改
struct stModelAction // 0xc
{
	WORD CurrentAction; // +0x0(0x2)
	WORD PriorAction; // +0x2(0x2)
	float AnimationFrame; // +0x4(0x4)
	float PriorAnimationFrame; // +0x8(0x4)
};
//客户度物品数据的结构体.不可修改
//可以自己添加函数,进行自定义处理,但是结构成员不能增加以及调整顺序
class CItem_ // 0x148
{
public:
	CItem_();
	~CItem_();
	void				Init();
	BOOL				IsItem();
	void				SetScriptData();
	const CItemScriptData*	GetScriptData();
	eITEM_CATEGORY		GetItemCategory();
	eITEM_KIND_A		GetItemKindA();
	eITEM_KIND_B		GetItemKindB();
	BYTE				GetItemItemOverlap();
	short				GetItemItemOverlapConvertType();
	eITEM_KIND_C		GetItemKindC();
	BYTE 				GetLevel()const ;
	BOOL 				GetLuck();
	BOOL 				GetSKill();
	BYTE 				GetOption3();
	BYTE 				GetEX()const ;//获得卓越属性,但是包含炎狼兽和翅膀这种占用卓越数值但是不是卓越属性的情况
	BYTE				GetTrueExOpt();//去除追加占用的卓越属性获得真实的卓越属性数值
	BYTE 				GetSet();
public:
	const CItemScriptData* m_pItemScriptData; // +0x0(0x4)
	int Type; // +0x4(0x4)
	int Level; // +0x8(0x4)
	char Part; // +0xc(0x1)
	BYTE Class; // +0xd(0x1)
	bool TwoHand; // +0xe(0x1)
	WORD DamageMin; // +0x10(0x2)
	WORD DamageMax; // +0x12(0x2)
	WORD SuccessfulBlocking; // +0x14(0x2)
	WORD Defense; // +0x16(0x2)
	WORD MagicDefense; // +0x18(0x2)
	WORD MagicPower; // +0x1a(0x2)
	BYTE WeaponSpeed; // +0x1c(0x1)
	WORD WalkSpeed; // +0x1e(0x2)
	BYTE Durability; // +0x20(0x1)
	BYTE m_byMaxDurability; // +0x21(0x1)
	BYTE Option1; // +0x22(0x1)
	BYTE ExtOption; // +0x23(0x1)
	WORD RequireStrength; // +0x24(0x2)
	WORD RequireDexterity; // +0x26(0x2)
	WORD RequireEnergy; // +0x28(0x2)
	WORD RequireVitality; // +0x2a(0x2)
	WORD RequireCharisma; // +0x2c(0x2)
	WORD RequireLevel; // +0x2e(0x2)
	BYTE SpecialNum; // +0x30(0x1)
	WORD Special[0x10]; // +0x32(0x20)
	float SpecialValue[0x10]; // +0x54(0x40)
	ULONG Key; // +0x94(0x4)
	BYTE bySelectedSlotIndex; // +0x98(0x1)
	union 
	{
		BYTE x; // +0x99(0x1)
		BYTE lineal_pos; // +0x99(0x1)//这个和x是联合体,同一地址但是同时只有一个有效
	};
	union 
	{
		BYTE y; // +0x9a(0x1)
		BYTE ex_src_type; // +0x9a(0x1)//这个和y是联合体,同一地址但是同时只有一个有效
	};
	WORD Jewel_Of_Harmony_Option; // +0x9c(0x2)
	WORD Jewel_Of_Harmony_OptionLevel; // +0x9e(0x2)
	bool m_bIs380Item; // +0xa0(0x1)
	BYTE bySocketOption[0x5]; // +0xa1(0x5)
	BYTE SocketCount; // +0xa6(0x1)
	BYTE SocketSeedID[0x5]; // +0xa7(0x5)
	BYTE SocketSphereLv[0x5]; // +0xac(0x5)
	BYTE SocketSeedSetOption; // +0xb1(0x1)
	int m_iElementalAttribute; // +0xb4(0x4)
	int m_iActiveRank; // +0xb8(0x4)
	int Number; // +0xbc(0x4)
	BYTE Color; // +0xc0(0x1)
	BYTE byColorState; // +0xc1(0x1)
	bool bPeriodItem; // +0xc2(0x1)
	bool bExpiredPeriod; // +0xc3(0x1)
	long lExpireTime; // +0xc4(0x4)
	bool bIsVIP; // +0xc8(0x1)
	BYTE byShopPeriodItemOption; // +0xc9(0x1)
	long lShopExpireDate; // +0xcc(0x4)
	bool bBindAccount; // +0xd0(0x1)
	bool bBindCharacter; // +0xd1(0x1)
	bool bBindTransactionCount; // +0xd2(0x1)
	BYTE bLeftTransactionCount; // +0xd3(0x1)
	bool bPackageItem; // +0xd4(0x1)
	BYTE btItemSellValueType; // +0xd5(0x1)
	int iItemSellValueCnt; // +0xd8(0x4)
	BYTE m_btLuckClass; // +0xdc(0x1)
	BYTE m_btOpt3Class; // +0xdd(0x1)
	BYTE m_btExOptClass[0x6]; // +0xde(0x6)
	BYTE m_btWingCoreType; // +0xe4(0x1)
	BYTE m_btWingCoreLV; // +0xe5(0x1)
	BYTE m_btWingCoreExOpt; // +0xe6(0x1)
	BYTE m_btWingCoreExOptClass[0x6]; // +0xe7(0x6)
	WORD m_wWingCoreDamage; // +0xee(0x2)
	BYTE m_btNewSpecialNum; // +0xf0(0x1)
	WORD m_wNewSpecial[0x6]; // +0xf2(0xc)
	float m_fNewSpecialValue[0x6]; // +0x100(0x18)
	struct stModelAction m_stModelAction; // +0x118(0xc)
	short m_shItemIllusionIndex; // +0x124(0x2)
	short m_shSoulFunsionGroup; // +0x126(0x2)
	BYTE m_btReserve[0x1a]; // +0x128(0x1a)	//预留空间,为以后用准备的,实在想用,请保持结构体总大小不变,同时从尾部用,前面的作者未来要用
	int RefCount; // +0x144(0x4)
};
//控制角色的结构体,这个结构体不能修改
typedef struct 
{
	char	chName[32];
	short	shLevel;//普通等级
	short	shMsLevel;//大师等级
	short	shClass;//职业
	BYTE	btBaseClass;//基本职业
	bool	bSecondClass;//是否二转职业
	bool	bThirdClass;//是否三转职业(大师)
}stHeroData, *pstHeroData;

//活动图标的大小固定是25x25请一定不要乱改,Main内部就是根据这个大小进行排列的
enum
{
	ACTIVITY_WIDTH = 25,
	ACTIVITY_HEIGHT = 25,
};
enum
{
	ACTIVITY_ID_TEST = 0, //活动UI的ID
};
struct stUIActivityData	//活动图标数据,这个结构体不能修改
{
	int		iID;			//活动ID,确保不一样,范围0~7
	void	*pClickCallBack; //点击图标的回调地址
	void	*pRenderCallBack;//显示的回调地址
	BYTE	btReserve[12];//预留
};
//客户端数据的一些结构体,这个可以自己改
typedef struct 
{
	int		Image_Frame_Back;//背景
	int		Image_Btn_Close;//关闭按钮
	int		Image_Frame_Down;//对话框底部
	int		Image_Frame_Up;//对话框顶部
	int		Image_Frame_Left;//对话框左边
	int		Image_Frame_Right;//对话框右边
	int		Image_Line1;//分割线(短)
	int		Image_Line2;//分割线(长)左右有纹路
	int		Image_Btn_L;//箭头左
	int		Image_Btn_R;//箭头右
	int		Image_Btn_Normal;//按钮
	int		Image_Btn_Small;//按钮(小)
	int		Image_Btn_VerySmall;//按钮(很小)
	int		Image_Btn_VeryVerySmall;//按钮(非常小)
	int		Image_Table_Top_Left;//一个框
	int		Image_Table_Top_Right;
	int		Image_Table_Bottom_Left;
	int		Image_Table_Bottom_Right;
	int		Image_Table_Top_Pixel;
	int		Image_Table_Bottom_Pixel;
	int		Image_Table_Left_Pixel;
	int		Image_Table_Right_Pixel;
	int		Image_Btn_Tab_Type1;//Tab框(大)(56,44)
	int		Image_Btn_Tab_Type2;//Tab框(小)(33,44)
	int		Image_TextInput_Type1;//输入框1(58,15)
	int		Image_TextInput_Type2;//输入框2(43,15)
	int		Image_TextInput_Type3;//输入框3(35,15)
	int		Image_Option_Button;//单选框(只能选一个)
	int		Image_CheckBox;//选择框
	int		Image_Gift;//X店用的礼物图标,用于测试活动窗口

}stClientData,*pstClientData;
extern stClientData	gstClientData;

//用于显示类似头衔图片的结构体
struct GameRankLogoData
{
	WORD  m_LogoSizeX;//X
	WORD  m_LogoSizeY;//Y
	BYTE bt_LogoRowCnt;//头衔每行的帧数
	BYTE bt_LogoCnt;//头衔的最大帧数
	BYTE bt_LogoSpeed;//播放的速度 1-3 越高越慢,设置2比较好
	//
	BYTE bt_LogoRunCnt;//跑的数据
	BYTE bt_LogoRunSpeed;//跑的数据
	//
	int	 iTexture;//载入的编号
	void Clear()
	{
		this->bt_LogoSpeed =2;
		this->bt_LogoCnt = 1;
		this->bt_LogoRunCnt =0;
		this->bt_LogoRunSpeed =0;
		this->bt_LogoRowCnt = 1;
		iTexture = -1;
	};
};
//
//使用宏命令简易代码
#define IMAGE_FRAME_BACK			gstClientData.Image_Frame_Back
#define IMAGE_FRAME_DWON			gstClientData.Image_Frame_Down
#define IMAGE_FRAME_UP				gstClientData.Image_Frame_Up
#define IMAGE_FRAME_LEFT			gstClientData.Image_Frame_Left
#define IMAGE_FRAME_RIGHT			gstClientData.Image_Frame_Right
#define IMAGE_FRAME_LINE1			gstClientData.Image_Line1
#define IMAGE_FRAME_LINE2			gstClientData.Image_Line2
#define IMAGE_ARROW_L				gstClientData.Image_Btn_L
#define IMAGE_ARROW_R				gstClientData.Image_Btn_R
#define IMAGE_BTN					gstClientData.Image_Btn_Normal
#define IMAGE_BTN_SMALL				gstClientData.Image_Btn_Small
#define IMAGE_BTN_VERYSMALL			gstClientData.Image_Btn_VerySmall
#define IMAGE_BTN_VERY_VERYSMALL	gstClientData.Image_Btn_VeryVerySmall
#define IMAGE_BTN_CLOSE				gstClientData.Image_Btn_Close
#define IMAGE_TABLE_TOP_LEFT		gstClientData.Image_Table_Top_Left
#define IMAGE_TABLE_TOP_RIGHT		gstClientData.Image_Table_Top_Right
#define IMAGE_TABLE_BOTTOM_LEFT		gstClientData.Image_Table_Bottom_Left
#define IMAGE_TABLE_BOTTOM_RIGHT	gstClientData.Image_Table_Bottom_Right
#define IMAGE_TABLE_TOP_PIXEL		gstClientData.Image_Table_Top_Pixel
#define IMAGE_TABLE_BOTTOM_PIXEL	gstClientData.Image_Table_Bottom_Pixel
#define IMAGE_TABLE_LEFT_PIXEL		gstClientData.Image_Table_Left_Pixel
#define IMAGE_TABLE_RIGHT_PIXEL		gstClientData.Image_Table_Right_Pixel
//
extern int		*MouseX;
extern int		*MouseY;
extern int      *MouseWheel;
extern bool		*MouseLButton;
extern bool		*MouseLButtonPush;//鼠标左键按下
extern bool		*MouseOnWindow;
extern int		*MouseUpdateTime;
extern int		*MouseUpdateTimeMax;
extern DWORD	*g_dwLastUIID;
extern DWORD	*g_dwActiveUIID;	
extern DWORD	*g_dwMouseUseUIID;		
extern DWORD	*g_dwKeyFocusUIID;
extern float	*g_fScreenRate_x;
extern float	*g_fScreenRate_y ;
extern UINT		*WindowWidth  ;
extern UINT		*WindowHeight ;
extern int		*g_iChatInputType ;
extern DWORD	dwBitmap_Font ;//BITMAP_FONT
extern DWORD	dwBitmap_InterfaceEx22 ;	//BITMAP_INTERFACE_EX+12
extern HWND		g_hWnd  ;//本来就是指针
extern HFONT	g_hFont ;//本来就是指针
extern HFONT	g_hFontBold ;//本来就是指针
extern HINSTANCE g_hInst ;//本来就是指针

//各种函数
bool CheckMouseIn(int x, int y, int width, int height);
//
typedef void (*pSaveIMEStatus)();
extern pSaveIMEStatus SaveIMEStatus;
typedef void (*pRestoreIMEStatus)();
extern pRestoreIMEStatus RestoreIMEStatus;
typedef void (*pCheckTextInputBoxIME)(int iMode);
extern pCheckTextInputBoxIME CheckTextInputBoxIME;
typedef BITMAP_t* (*pGetBitmapTexture)(GLuint uiBitmapIndex);
extern pGetBitmapTexture GetBitmapTexture;
typedef void (*pRenderBitmap)(int Texture,float x,float y,float Width,float Height,float u,float v,float uWidth,float vHeight,bool Scale,bool StartScale,float Alpha);//Scale 根据分辨率自动调整大小 StartScale 根据分辨率自动调整起始坐标
extern pRenderBitmap RenderBitmap;
typedef void (*pEnableAlphaTest)(bool DepthMask);//默认true
extern pEnableAlphaTest EnableAlphaTest;
typedef void (*pRenderColor)(float x,float y,float Width,float Height,float Alpha,int Flag);
extern pRenderColor RenderColorType;
typedef void (*pEndRenderColor)();
extern pEndRenderColor EndRenderColor;
typedef void (*pDisableAlphaBlend)();
extern pDisableAlphaBlend DisableAlphaBlend;
typedef void (*pSetLineColor)(int iType, float fAlphaRate);//fAlphaRate是1.0
extern pSetLineColor SetLineColor;
typedef void (*pEnableAlphaBlend)();//  [4/23/2026 Hugo]
extern pEnableAlphaBlend EnableAlphaBlend;
//
class CNewUIManager;
class CNewUIObj;
typedef void (__thiscall* pAddUIObj)(CNewUIManager * This, DWORD dwKey, CNewUIObj* pUIObj);
typedef void (__thiscall* pRemoveUIObj)(CNewUIManager * This, CNewUIObj* pUIObj);
extern pAddUIObj AddUIObjRenewal;
extern pRemoveUIObj RemoveUIObjRenewal;
//////////////////////////////////////////////////////////////////////////
class CNewUI3DRenderMng;
class INewUI3DRenderObj;
typedef void (*UI_2DEFFECT_CALLBACK)(LPVOID pClass, DWORD dwParamA, DWORD dwParamB);
typedef void (__thiscall* pAdd3DRenderObj)(CNewUI3DRenderMng * This, INewUI3DRenderObj* pObj, float fZOrder);
typedef void (__thiscall* pRemove3DRenderObj)(CNewUI3DRenderMng * This, INewUI3DRenderObj* pObj);
typedef void (__thiscall* pRenderUI2DEffect)(CNewUI3DRenderMng * This, float fZOrder, UI_2DEFFECT_CALLBACK pCallbackFunc, LPVOID pClass, DWORD dwParamA, DWORD dwParamB);
typedef void (__thiscall* pDeleteUI2DEffectObject)(CNewUI3DRenderMng * This, UI_2DEFFECT_CALLBACK pCallbackFunc);
extern pAdd3DRenderObj Add3DRenderObjRenewal;
extern pRemove3DRenderObj Remove3DRenderObjRenewal;
extern pRenderUI2DEffect RenderUI2DEffectRenewal;
extern pDeleteUI2DEffectObject DeleteUI2DEffectObjectRenewal;
//
typedef bool (__thiscall* pIsVisible_UISystem)(void* This, DWORD dwKey);
typedef void (__thiscall* pShow_UISystem)(void* This, DWORD dwKey);
typedef void (__thiscall* pHide_UISystem)(void* This, DWORD dwKey);
typedef void (__thiscall* pToggle_UISystem)(void* This, DWORD dwKey);
typedef void (__thiscall* pHideAll_UISystem)(void* This);
typedef void (__thiscall* pHideAllGroupA_UISystem)(void* This);
typedef void (__thiscall* pHideAllGroupB_UISystem)(void* This);
extern pIsVisible_UISystem IsVisible_UISystem;
extern pShow_UISystem Show_UISystem;
extern pHide_UISystem Hide_UISystem;
extern pToggle_UISystem Toggle_UISystem;//UI状态切换,开启的话就关闭,关闭的话就开启
extern pHideAll_UISystem HideAll_UISystem;
extern pHideAllGroupA_UISystem HideAllGroupA_UISystem;
extern pHideAllGroupB_UISystem HideAllGroupB_UISystem;
//////////////////////////////////////////////////////////////////////////
typedef HDC (__thiscall*pGetFontDC)(void *This);
extern pGetFontDC GetFontDCRenewal;
typedef BYTE* (__thiscall*pGetFontBuffer)(void *This);
extern pGetFontBuffer GetFontBufferRenewal;
typedef DWORD (__thiscall*pGetTextColor)(void *This);
extern pGetTextColor GetTextColorRenewal;
typedef DWORD (__thiscall*pGetBgColor)(void *This);
extern pGetBgColor GetBgColorRenewal;
typedef void (__thiscall*pSetTextColor_RGBA)(void *This,BYTE byRed, BYTE byGreen, BYTE byBlue, BYTE byAlpha);
extern pSetTextColor_RGBA SetTextColor_RGBA_Renewal;
typedef void (__thiscall*pSetTextColor_DWORD)(void *This,DWORD dwColor);
extern pSetTextColor_DWORD SetTextColor_DWORD_Renewal;
typedef void (__thiscall*pSetBgColor_RGBA)(void *This,BYTE byRed, BYTE byGreen, BYTE byBlue, BYTE byAlpha);
extern pSetBgColor_RGBA SetBgColor_RGBA_Renewal;
typedef void (__thiscall*pSetBgColor_DWORD)(void *This,DWORD dwColor);
extern pSetBgColor_DWORD SetBgColor_DWORD_Renewal;
typedef void (__thiscall*pSetFont)(void *This,HFONT hFont);
extern pSetFont SetFontRenewal;
typedef void (__thiscall*pRenderText)(void *This,int iPos_x, int iPos_y, const char* pszText, int iBoxWidth, int iBoxHeight, int iSort, SIZE* lpTextSize);
extern pRenderText RenderTextRenewal;
//////////////////////////////////////////////////////////////////////////
typedef bool (*pIsNone)(int iVirtKey);
extern pIsNone IsNone;
typedef bool (*pIsRelease)(int iVirtKey);
extern pIsRelease IsRelease;
typedef bool (*pIsPress)(int iVirtKey);
extern pIsPress IsPress;
typedef bool (*pIsRepeat)(int iVirtKey);
extern pIsRepeat IsRepeat;
//////////////////////////////////////////////////////////////////////////
typedef void (*pRenderImageType1)(GLuint uiImageType, float x, float y, float width, float height);
typedef void (*pRenderImageType2)(GLuint uiImageType, float x, float y, float width, float height, float su, float sv,float uw, float vh, DWORD color);
typedef void (*pRenderImageType3)(GLuint uiImageType, float x, float y, float width, float height, float su, float sv, DWORD color);
typedef void (*pRenderImageType4)(GLuint uiImageType, float x, float y, float width, float height, float su, float sv);
extern pRenderImageType1 RenderImageType1;
extern pRenderImageType2 RenderImageType2;
extern pRenderImageType3 RenderImageType3;
extern pRenderImageType4 RenderImageType4;
//////////////////////////////////////////////////////////////////////////
typedef void (*pResetMouseLButton)();
typedef void (*pResetMouseRButton)();
extern pResetMouseLButton ResetMouseLButton;
extern pResetMouseRButton ResetMouseRButton;
//////////////////////////////////////////////////////////////////////////
typedef const CItemScriptData* (*pGetItemScriptData)(DWORD dwItemKey);
typedef BYTE (__thiscall*pGetItemTrueExOpt)(CItem_ *This);
typedef void (__thiscall*pItemInit)(CItem_ *This);
typedef void (*pRenderItem3D)(float sx,float sy,float Width,float Height,int Type,int Level,int Option1,int ExtOption,bool PickUp, int iMeshIndex, int iTextureIndex, int iWingCoreType, int iWingCoreLV,stModelAction *pstModelAction,bool bPlayAnimation);
typedef void (*pRenderNumberOfItem)(POINT Pos,CItem_* pItem,float fWidth,float fHeight,float fWidth2,float fSize,bool UseItemCoord);
typedef void (*pRenderItemTooltip)(INT iSX, INT iSY, CItem_* pItem, BOOL bSell, INT iInvenType, BOOL bItemTextListBoxUse);
typedef CItem_* (*pMngCreateItem)(BYTE* pbyItemPacket);
typedef void (*pMngDeleteItem)(CItem_* pItem);
typedef int (*pGetInvItemCount)(short siType, int iLevel);//获取背包中物品的数量,iLevel设置-1就是不检测等级
typedef CItem_* (*pMngCreateItem2)(BYTE* pbyItemPacket);
typedef void (*pMngCopyItem)(CItem_* pItem1 ,CItem_* pItem2);//复制pItem2到pItem1
extern pGetItemScriptData GetItemScriptData;
extern pGetItemTrueExOpt GetItemTrueExOpt;
extern pItemInit ItemInit;
extern pRenderItem3D RenderItem3D;
extern pRenderNumberOfItem RenderNumberOfItem;
extern pRenderItemTooltip RenderItemTooltip;
extern pMngCreateItem MngCreateItem;
extern pMngDeleteItem MngDeleteItem;
extern pGetInvItemCount GetInvItemCount;
extern pMngCreateItem2 MngCreateItem2;
extern pMngCopyItem MngCopyItem;
//////////////////////////////////////////////////////////////////////////
typedef int (*pGetBitmapEnumData)(char* chData);
extern pGetBitmapEnumData GetBitmapEnumData;
typedef HRESULT (*pPlayBuffer)(int Buffer,void *Object,BOOL bLooped);
extern pPlayBuffer PlayBuffer;
typedef void (*pSendExitNpc)();
extern pSendExitNpc SendExitNpc;//关闭NPC界面后必须要发送的封包,不然会导致无法使用各种功能
typedef bool (*pCommonMessageBox)(int MessageType, unicode::t_string& strMsg1,unicode::t_string& strMsg2,unicode::t_string& strMsg3, BYTE FontType, DWORD dwColor,void *pOKCallBack,void *pOKData,void *pCancelCallBack,void *pCancelData);
extern pCommonMessageBox CommonMessageBox;
typedef stHeroData* (*pGetHeroData)();
extern pGetHeroData GetHeroData;
typedef bool (*pLoadBitmapData)(const char* szFileName, GLuint uiTextureIndex, GLuint uiFilter, GLuint uiWrapMode);//uiFilter一般设置为GL_NEAREST或GL_LINEAR
typedef void (*pDeleteBitmapData)(GLuint uiTextureIndex);
extern pLoadBitmapData LoadBitmapData;
extern pDeleteBitmapData DeleteBitmapData;
typedef void (*pSocketInit)();
typedef void (*pSocketAddData)(void *pSrc, WORD wSize);
typedef void (*pSocketSend)();
extern pSocketInit SocketInit;
extern pSocketAddData SocketAddData;
extern pSocketSend SocketSend;
typedef void (*pAddActivityUIData)(stUIActivityData *stData);
typedef void (*pDelActivityUIData)(int iID);
extern pAddActivityUIData AddActivityUIData;
extern pDelActivityUIData DelActivityUIData;
typedef void (*pReqCharacterViewInfo)(char *chName);
extern pReqCharacterViewInfo ReqCharacterViewInfo;// 通过角色名字查询角色信息(只能获取数据库内保存的数据,无法获得实时数据) [4/16/2026 Hugo]
typedef void (*pModelViewInit)(int iPos_x, int iPos_y,int iWidth, int iHeight,BYTE btCLass,BYTE * btEquip,float fScale,bool bCanControl,bool bShowRider);
typedef void (*pModelViewRender)();
typedef void (*pModelViewUpdateMouseEvent)();
extern pModelViewInit ModelViewInit;
extern pModelViewRender ModelViewRender;
extern pModelViewUpdateMouseEvent ModelViewUpdateMouseEvent;
//////////////////////////////////////////////////////////////////////////

//封装函数
//以下RenderImage是对RenderImageType1~RenderImageType4函数的重新封装的重载函数,可以自动适应
void RenderImage(GLuint uiImageType, float x, float y, float width, float height);
void RenderImage(GLuint uiImageType, float x, float y, float width, float height, float su, float sv);
void RenderImage(GLuint uiImageType, float x, float y, float width, float height, float su, float sv, DWORD color);
void RenderImage(GLuint uiImageType, float x, float y, float width, float height, float su, float sv,float uw, float vh, DWORD color = RGBA(255,255,255,255));
//弹窗
bool CustomSetCommonMessageBox(MESSAGE_TYPE MessageType, unicode::t_string& strMsg1,unicode::t_string& strMsg2,unicode::t_string& strMsg3, MESSAGE_TEXT_TYPE FontType = MSGBOX_FONT_NORMAL, DWORD dwColor = _ARGB(255, 255, 255, 255),
	void *pOKCallBack = NULL,void *pOKData = NULL,void *pCancelCallBack = NULL,void *pCancelData = NULL);
void RenderColor(float x,float y,float Width,float Height,float Alpha = 0.f,int Flag = 0);
char * GetAccountID();//获得账号信息,最多10个BYTE长度
int GetSceneFlag();//判断当前的客户端的状态 2是选线界面 4是角色选择状态 5是游戏状态

//
