#pragma once


typedef void (*pCustomMainDSDataSend)(int aIndex,BYTE *aRecv, int aLen);//发送指定封包
extern pCustomMainDSDataSend	CustomMainDSDataSend;