#pragma once

//请确保客户端发送过来的封包结构体数据要对齐,最好结构体内都是BYTE类型
//如果想用别的类型要么手动对齐,要么用 #pragma pack(push, 1)//结构体对齐
//以上不懂的百度,然后自己多试试

//客户端请求封包
struct PMSG_TEST_REQ
{
	PBMSG_HEAD2	h;
	BYTE	Data[4];
};
//服务器端发送0xC1封包
struct PMSG_TEST_RESULT
{
	PBMSG_HEAD2	h;
	BYTE	Data[4];
};
//服务器端发送0xC2封包
struct PWMSG_TEST_RESULT
{
	PWMSG_HEAD2	h;
	BYTE	Data[4];
};

typedef struct
{
	PWMSG_HEAD2	h;
	char  ReqName[11];
	BYTE  Class;				
	short WholeLevel;				
	short Str;					
	short Dex;					
	short Vit;					
	short Energy;				
	short Leadership;	
	int	  FruitPoint;
	BYTE  PkLevel;
	BYTE  dbEqiment[MAX_EQUIPMENT*PACKET_ITEM_LENGTH];//物品	
	BYTE  btCharSet[MAX_ITEMDBBYTE];
	char  GuildName[11];
	BYTE  GuildStatus;	
	BYTE  RankLogo;//1罗兰 2冰风城主
}PMSG_VIEWCHARINFO_ANS, *LPPMSG_VIEWCHARINFO_ANS;

//////////////////////////////////////////////////////////////////////////
//服务器端发送0xC1封包
struct PMSG_DS_TEST_RESULT
{
	PBMSG_HEAD2	h;
	short	shIndex;
	BYTE	Data[4];
};
//服务器端发送0xC2封包
struct PWMSG_DS_TEST_RESULT
{
	PWMSG_HEAD2	h;
	short	shIndex;
	BYTE	Data[4];
};