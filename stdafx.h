// stdafx.h : 标准系统包含文件的包含文件，
// 或是经常使用但不常更改的
// 特定于项目的包含文件
//

#pragma once

#include "targetver.h"

#define WIN32_LEAN_AND_MEAN             //  从 Windows 头文件中排除极少使用的信息
// Windows 头文件:
#include <windows.h>
#include <winbase.h>
#include <process.h>
#include <stdio.h>
#include <conio.h>
#include <math.h>
#include <iostream>
#include <ctime>
#include <fstream>
#include <atltime.h>
#include <io.h>
#include <fcntl.h>
#include <map>
#include <iostream>
#include <string>
#include <deque>	//uicontrols加入
#include <Imm.h>	//uicontrols加入
#include <gl\GL.h>
#include <list>
#include <vector>
#pragma comment(lib, "Opengl32.lib")
using namespace std;

//#define DEBUGMODE			//调试模式,不使用的时候屏蔽即可,开放后可以使用printf显示调试信息

//----------------------------------------------------------------------------------------
//忽略警告
#pragma warning(disable:4244)
#pragma warning(disable:4305)
#pragma warning(disable:4996)
//----------------------------------------------------------------------------------------
#include "ProDef.h"//协议的结构体
#include "ReadScript.h"//读取文档
#include "GameStruct.h"//各种结构体
#include "GameDefine.h"//各种预定义
#include "GameFunction.h"//各种游戏函数
#include "SQLConnect.h"//SQL连接
#include "UIDefine.h"
#include "ProtocolStruct.h"//协议结构体
//----------------------------------------------------------------------------------------
#define CONFIG_FILE_PATH			".\\CustomDeveloperMode\\CustomDeveloperMode.ini"
#define JOBBALANCE_FILE_PATH		".\\CustomDeveloperMode\\CustomJobBalance.txt"
#define LOADFILELOGMSG_FAIL			"[开发者] 载入 %s 失败."
#define LOADFILELOGMSG_SUCCESS		"[开发者] 载入 %s 成功."
//----------------------------------------------------------------------------------------
#define MUDEVELOPERMODE_API extern "C" __declspec(dllexport)
#define SAFE_DELETE(p)  { if(p) { delete (p);     (p)=NULL; } }
#define CHECK_LIMIT(C_VALUE, C_MAX) (C_VALUE<0?FALSE:C_VALUE>(C_MAX-1)?FALSE:TRUE)

