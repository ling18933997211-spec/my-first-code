#pragma once

struct PMSG_POSTNOTICE
{
	PBMSG_HEAD	h;
	char		AccountID[10];
	char		Notice[60];
	BYTE		Type;//0是广告黄底 1是组队蓝底 2是透明
};
//T帐号下线
typedef void ( __stdcall*pDelUser_JS)(char * szAccountID);
//发送世界公告,aIndex设置-1即可
typedef void (*pGJPostNoticeSend)(int aIndex, PMSG_POSTNOTICE * lpMsg);

extern pGJPostNoticeSend	GJPostNoticeSend;
extern pDelUser_JS	DelUser_JS;	
extern pLogAdd		LogAdd_JS;
extern pLogAddC		LogAddC_JS;
extern pLogAddTD	LogAddTD_JS;
