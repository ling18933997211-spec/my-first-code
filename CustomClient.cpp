#include "stdafx.h"
#include "CustomClient.h"
#include "NewUIWidgetTestSystem.h"
#include "UIDefine.h"
#include "NewUISystem.h"
#include "UIRenderText.h"

#pragma comment(lib, "UIControl.lib") //引用客户端专用的界面静态库库
MUDEVELOPERMODE_API void UIMainData(void *pData);// UIControl.lib内函数 [3/17/2026 Hugo]
stClientData	gstClientData;

//注意:客户端开发者功能只有LV3才能使用
//注意:客户端开发者的源码必须用VS2010编译,或者同时安装vs2026和vs2010后,
//		在vs2026打开源码在菜单->[项目]->[配置属性]->[常规]->[平台工具集]选择v100进行编译即可
/*
客户端开发者目标
1.点击NPC触发UI进行互动  2.左下角活动图标点击触发UI进行互动 3.未来开放接口可以自己重写血条以及TAB地图等

源码中测试NPC的编号是1259,可以自己修改

---客户端---

1.客户端初始化
	ClientDataGet()->ClientDataInit()->LoadMainSceneInterface()

2.客户端结束
	UnloadMainSceneInterface()

3.客户端数据封包
	发送	SocketInit()->SocketAddData()->SocketSend()
	接受	ClientReciveData()

4.UI结构
	触发方式:
	1.点击NPC触发			ClientNpcTalk()
	2.点击活动UI区域图标触发	UIActivity1Click()

	代码结构:
	主要看NewUIWidgetTestSystem.cpp
		UI类有3个父类
		1.CNewUIObj是UI的控制器,把UI类编写好后通过m_pNewUIMng->AddUIObj(INTERFACE_CUSTOM_UI_TEST1, this)加入UI控制器,内部调用虚函数使用
		具体看CNewUIObj父类INewUIBase的几个纯虚函数
		2.CNewUIControl是各种UI控件的父类,里面继承了各种控件的整体使用,也可以单独把这些控件来使用,具体看源码中的例子(相关控件的源码已经封装,可以通过头文件来使用,但是不能修改这些头文件)
		3.INewUI3DRenderObj是3D控制器,主要是处理物品模型显示以及配套显示物品属性的,通过m_pNewUI3DRenderMng->Add3DRenderObj(this, INVENTORY_CAMERA_Z_ORDER);加入

5.其他函数
具体请看UIDefine.h,里面有各种函数,各种说明,有些没有加注释请自己尝试使用

---服务端---

服务器端主要就是开放了点击NPC的触发接口以及接受指定封包的接口

重要说明:

客户端的UI中关闭UI使用SendExitNpc()必须和服务器端CustomSetIfState配套使用
	如果使用了就要通过CustomGetIfState获得使用状态,如果有才能继续检测
	如果不用,这2个函数都别用,那么CustomGetIfState获得使用状态,如果没有才能继续检测
	这样可以防止复制
*/
//////////////////////////////////////////////////////////////////////////
//启动后调用顺序1.ClientDataGet 2.ClientDataInit 3.LoadMainSceneInterface 
//客户端的界面不管是什么分辨率,UI最后都是根据比例调整为640X480
//////////////////////////////////////////////////////////////////////////
//接受main内的各种数据
MUDEVELOPERMODE_API void ClientDataGet(void *pData1,void *pData2)
{
#ifdef DEBUGMODE
	InitConsole();
#endif
	//传递数据到UIControl.lib静态库中,那么很多定义的函数和变量才能可以使用
	UIMainData(pData2);
}

//开发者数据初始化
MUDEVELOPERMODE_API void ClientDataInit()
{
	memset(&gstClientData,0,sizeof(stClientData));
	//图片ID获取,请参考BitmapData.txt(把游戏内已经载入过的图片直接获取ID)
	gstClientData.Image_Frame_Back = GetBitmapEnumData("BITMAP_INTERFACE_NEW_MESSAGEBOX_BEGIN+3");
	gstClientData.Image_Btn_Close = GetBitmapEnumData("BITMAP_MINI_MAP_BEGIN+6");
	gstClientData.Image_Frame_Down = GetBitmapEnumData("BITMAP_INTERFACE_NEW_PERSONALINVENTORY_BEGIN+4");
	gstClientData.Image_Frame_Up = GetBitmapEnumData("BITMAP_OPTION_BEGIN");
	gstClientData.Image_Frame_Left = GetBitmapEnumData("BITMAP_OPTION_BEGIN+1");
	gstClientData.Image_Frame_Right = GetBitmapEnumData("BITMAP_OPTION_BEGIN+2");
	gstClientData.Image_Line1 = GetBitmapEnumData("BITMAP_OPTION_BEGIN+3");
	gstClientData.Image_Line2 = GetBitmapEnumData("BITMAP_INTERFACE_MYQUEST_WINDOW_BEGIN");
	gstClientData.Image_Btn_L = GetBitmapEnumData("BITMAP_INTERFACE_QUEST_PROGRESS_BEGIN");
	gstClientData.Image_Btn_R = GetBitmapEnumData("BITMAP_INTERFACE_QUEST_PROGRESS_BEGIN+1");
	gstClientData.Image_Btn_Normal = GetBitmapEnumData("BITMAP_INTERFACE_NEW_MESSAGEBOX_BEGIN+7");
	gstClientData.Image_Btn_Small = GetBitmapEnumData("BITMAP_INTERFACE_NEW_MESSAGEBOX_BEGIN+8");
	gstClientData.Image_Btn_VerySmall = GetBitmapEnumData("BITMAP_INTERFACE_NEW_MESSAGEBOX_BEGIN+10");
	gstClientData.Image_Btn_VeryVerySmall = GetBitmapEnumData("BITMAP_BTN_EMPTY_VERY_SMALL_SMALL");
	gstClientData.Image_Table_Top_Left = GetBitmapEnumData("BITMAP_INTERFACE_NEW_INVENTORY_BASE_BEGIN+1");
	gstClientData.Image_Table_Top_Right = GetBitmapEnumData("BITMAP_INTERFACE_NEW_INVENTORY_BASE_BEGIN+2");
	gstClientData.Image_Table_Bottom_Left = GetBitmapEnumData("BITMAP_INTERFACE_NEW_INVENTORY_BASE_BEGIN+3");
	gstClientData.Image_Table_Bottom_Right = GetBitmapEnumData("BITMAP_INTERFACE_NEW_INVENTORY_BASE_BEGIN+4");
	gstClientData.Image_Table_Top_Pixel = GetBitmapEnumData("BITMAP_INTERFACE_NEW_INVENTORY_BASE_BEGIN+5");
	gstClientData.Image_Table_Bottom_Pixel = GetBitmapEnumData("BITMAP_INTERFACE_NEW_INVENTORY_BASE_BEGIN+6");
	gstClientData.Image_Table_Left_Pixel = GetBitmapEnumData("BITMAP_INTERFACE_NEW_INVENTORY_BASE_BEGIN+7");
	gstClientData.Image_Table_Right_Pixel = GetBitmapEnumData("BITMAP_INTERFACE_NEW_INVENTORY_BASE_BEGIN+8");
	gstClientData.Image_Btn_Tab_Type1 = GetBitmapEnumData("BITMAP_GUILDINFO_BEGIN");
	gstClientData.Image_Btn_Tab_Type2 = GetBitmapEnumData("BITMAP_MACRO_UI_ADD_BEGIN");
	gstClientData.Image_TextInput_Type1 = GetBitmapEnumData("BITMAP_STRINGSIZE1");
	gstClientData.Image_TextInput_Type2 = GetBitmapEnumData("BITMAP_STRINGSIZE2");
	gstClientData.Image_TextInput_Type3 = GetBitmapEnumData("BITMAP_STRINGSIZE3");
	gstClientData.Image_Option_Button = GetBitmapEnumData("BITMAP_MACRO_UI_BEGIN+1");
	gstClientData.Image_CheckBox = GetBitmapEnumData("BITMAP_OPTION_BEGIN+5");
	gstClientData.Image_Gift = GetBitmapEnumData("BITMAP_INGAMESHOP_FRAME+7");
	//printf("[开发者]1获得数据是 %d\n",gstClientData.Image_Btn_Small);//31771

	//载入图片,BITMAP_VIP_LOGO_TEST是图片的ID
	LoadBitmapData("Interface\\RankLogo\\VIP1.tga", BITMAP_VIP_LOGO_TEST, GL_NEAREST, GL_CLAMP);

	//设置活动UI数据
	UIActivityInit();
}

class CNewUIManager;
class CNewUI3DRenderMng;
//UI界面初始化
MUDEVELOPERMODE_API void LoadMainSceneInterface(CNewUIManager* pNewUIMng, CNewUI3DRenderMng* pNewUI3DRenderMng)
{
#ifdef DEBUGMODE
	//printf("[开发者 LoadMainSceneInterface\n]");
#endif
	g_pNewUIWidgetTestSystem = new CNewUIWidgetTestSystem;
	g_pNewUIWidgetTestSystem->Create(pNewUIMng,pNewUI3DRenderMng,NULL,true);
}
//UI界面结束处理
MUDEVELOPERMODE_API void UnloadMainSceneInterface()
{
#ifdef DEBUGMODE
	//printf("[开发者 UnloadMainSceneInterface\n]");
#endif
	SAFE_DELETE(g_pNewUIWidgetTestSystem);
}
//开启某个UI的时候,采取的动作
MUDEVELOPERMODE_API void ShowInterface(DWORD dwKey)
{
	//printf("开启窗口 %d\n",dwKey);
	if (dwKey == INTERFACE_CUSTOM_UI_TEST1)
	{
		if (g_pNewUIWidgetTestSystem)
		{
			CNewUISystem::HideAll();//关闭其他所有界面
			g_pNewUIWidgetTestSystem->OpeningProcess();
		}
	}
}
//关闭某个UI的时候,采取的动作
MUDEVELOPERMODE_API void HideInterface(DWORD dwKey)
{
	//printf("隐藏窗口 %d\n",dwKey);
	if (dwKey == INTERFACE_CUSTOM_UI_TEST1)
	{
		if (g_pNewUIWidgetTestSystem)
		{
			g_pNewUIWidgetTestSystem->ClosingProcess();
		}
	}
}
//如果角色打开某些UI时移动走路会关闭UI
MUDEVELOPERMODE_API void UpdateSendMoveInterface()
{
	//printf("角色移动是否要关闭窗口\n");
	if(CNewUISystem::IsVisible(INTERFACE_CUSTOM_UI_TEST1))
	{
		CNewUISystem::Hide(INTERFACE_CUSTOM_UI_TEST1);
	}
}
//在开启某些UI窗口时无法开启其他窗口,返回false代表无法开启其他窗口了
MUDEVELOPERMODE_API bool CanUpdateKeyEvent()
{
	if(CNewUISystem::IsVisible(INTERFACE_CUSTOM_UI_TEST1))
	{
		return false;
	}
	return true;
}

//物品在指定UI界面内,鼠标点上去是否会旋转
//RenderItem3D函数内部调用
MUDEVELOPERMODE_API bool CanItemRotateInterface(DWORD dwKey, int x, int y, short ItemType)
{
	switch(dwKey)
	{
	case INTERFACE_CUSTOM_UI_TEST1:
		{
			if(CNewUISystem::IsVisible(INTERFACE_CUSTOM_UI_TEST1))
			{
				if (g_pNewUIWidgetTestSystem && g_pNewUIWidgetTestSystem->InRect(x,y))//确保在UI界面内
				{
					return true;
				}
			}
		}
		break;
	//其他UI继续进行检测
	}
	return false;
}
//界面是否要放物品模型显示
//在指定UI界面中物品的大小缩放,越大基本就保持不变,设置10000基本就是原始大小
//越小,物品模型会缩小的越小
//ChangeScaleIn已经是内部设置过的(根据物品的大小),和合成工厂的缩小倍数一样
//如果想调大或者再调小,请把ChangeScaleIn按照比例进行放到或者缩小
//最后给ChangeScaleOut就行了
//RenderItem3D函数内部调用
MUDEVELOPERMODE_API bool SetItemInterfaceChangeScale(DWORD dwKey, int x, int y, short ItemType, float ChangeScaleIn, float & ChangeScaleOut)
{
	switch(dwKey)
	{
	case INTERFACE_CUSTOM_UI_TEST1:
		{
			if(CNewUISystem::IsVisible(INTERFACE_CUSTOM_UI_TEST1))
			{
				if (g_pNewUIWidgetTestSystem && g_pNewUIWidgetTestSystem->InRect(x,y))//确保在UI界面内
				{
					//可以自己通过ItemType来进一步调整缩放的比例
					/*
					const CItemScriptData* pItemScriptData = GetItemScriptData(Type);
					if(pItemScriptData)
					{
						pItemScriptData->m_byWidth;//宽度
						pItemScriptData->m_byHeight;//高度
					}
					*/
					ChangeScaleOut = ChangeScaleIn;
					return true;
				}
			}
		}
		break;
	//其他UI继续进行检测
	}
	
	return false;
}

//接受服务器端发送的0XBE封包数据
MUDEVELOPERMODE_API void ClientReciveData(BYTE *ReceiveBuffer)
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
			PMSG_TEST_RESULT  * lpMsg = (PMSG_TEST_RESULT *)ReceiveBuffer;
			if(CNewUISystem::IsVisible(INTERFACE_CUSTOM_UI_TEST1))
			{
				if (g_pNewUIWidgetTestSystem )//
				{
					g_pNewUIWidgetTestSystem->GetData(0,lpMsg->Data);
				}
			}
		}break;
	case 0x1:
		{
			PWMSG_TEST_RESULT  * lpMsg = (PWMSG_TEST_RESULT *)ReceiveBuffer;
			if(CNewUISystem::IsVisible(INTERFACE_CUSTOM_UI_TEST1))
			{
				if (g_pNewUIWidgetTestSystem )//
				{
					g_pNewUIWidgetTestSystem->GetData(1,lpMsg->Data);
				}
			}
		}break;
	}
}

//点击NPC获得数据,用于判断是打开哪个NPC,需要和服务器端配套使用
MUDEVELOPERMODE_API void ClientNpcTalk(int iValue,BYTE btArg1,BYTE btArg2,BYTE btArg3,BYTE btArg4)
{
	//iValue范围在ENUM_NPCTALK_CUSTOM_BEGIN和ENUM_NPCTALK_CUSTOM_END之间
	if (iValue >= ENUM_NPCTALK_CUSTOM_BEGIN && iValue <= ENUM_NPCTALK_CUSTOM_END)
	{
		switch(iValue)
		{
		case ENUM_NPCTALK_CUSTOM_TEST1:
			CNewUISystem::Show(INTERFACE_CUSTOM_UI_TEST1);
			//printf("[开发者] 获得数据 %d-%d-%d-%d\n",btArg1,btArg2,btArg3,btArg4);
			break;
		}
	}
}

//////////////////////////////////////////////////////////////////////////
//这里实现点击活动图标后,显示新的UI,需要自己实现
void UIActivity1Click()
{
	//CNewUISystem::Show(INTERFACE_CUSTOM_UI_TEST1);  这样显示指定的UI
}
//单个活动图标的显示,可以参照VIP头衔使用动态的活动图标
void UIActivity1Render(POINT Data)
{
	RenderImage(gstClientData.Image_Gift, Data.x, Data.y, ACTIVITY_WIDTH, ACTIVITY_HEIGHT);
	if( CheckMouseIn(Data.x, Data.y, ACTIVITY_WIDTH, ACTIVITY_HEIGHT) )
	{
		CUIRenderText::RenderText("活动UI提示说明",Data.x+ACTIVITY_WIDTH/2, Data.y-10,100,0,g_hFont,eGold,Color4f(0,0,0,0),RT3_SORT_LEFT);//
	}
}
//左下角活动UI初始化
void UIActivityInit()
{
	stUIActivityData stData;
	stData.iID = ACTIVITY_ID_TEST;
	stData.pClickCallBack = (void *)&UIActivity1Click;
	stData.pRenderCallBack = (void *)&UIActivity1Render;
	
	//加入数据
	if (AddActivityUIData)
	{
		AddActivityUIData(&stData);
		//stData.iID = ACTIVITY_ID_TEST+1;
		//AddActivityUIData(&stData);
		//stData.iID = ACTIVITY_ID_TEST+2;
		//AddActivityUIData(&stData);
	}
}
//////////////////////////////////////////////////////////////////////////
MUDEVELOPERMODE_API void ReceiveCharcterViewInfoData(const BYTE *ReceiveBuffer)
{
	LPPMSG_VIEWCHARINFO_ANS Data = (LPPMSG_VIEWCHARINFO_ANS)ReceiveBuffer;
	//printf("获取角色信息 %s\n",Data->ReqName);
	if (g_pNewUIWidgetTestSystem)//
	{
		g_pNewUIWidgetTestSystem->GetViewInfoData(Data);
	}
}
//信息获取失败
MUDEVELOPERMODE_API void ReceiveCharcterViewError()
{
	unicode::t_string strMsgbox = "获取角色信息失败";
	unicode::t_string strMsgbox2 = ""; 
	CustomSetCommonMessageBox(MSGBOX_COMMON_TYPE_OK,strMsgbox,strMsgbox2,strMsgbox2,MSGBOX_FONT_NORMAL,eWhite);
}
//返回false使用原来的tab小地图,返回ture开启自定义的tab小地图
MUDEVELOPERMODE_API bool UseCustomTabMap()
{
	return false;
}
//用于显示和触发新的tab小地图
MUDEVELOPERMODE_API void CustomTabMap()
{
	//CNewUISystem::Show(INTERFACE_CUSTOM_UI_TEST1); 请触发自己研发的TAB小地图UI
}
//判断自定义的地图是否已经显示,如果返回true,那么其他热键将无法使用,必须先关闭地图
MUDEVELOPERMODE_API bool CustomTabMapIsShow()
{
	return false;
	//return CNewUISystem::IsVisible(INTERFACE_CUSTOM_UI_TEST1);//判断自定义的地图是否已经显示
}
//读取新地图
//MapID是地图编号 WorldName是读取的地图文件夹名称
MUDEVELOPERMODE_API void OpenWorld(BYTE MapID,char *WorldName)
{
	//如果是需要自定义TAB地图的朋友,可以在这里卸载之前的地图数据,载入新的地图数据
}
//返回false使用main内置的原来的血条函数,返回ture使用自定义的血条函数
MUDEVELOPERMODE_API bool UseCustomHPSD()
{
	return false;
	//return true;
}
//自定义的血条函数,例子代码和main内源码一致,可以自己自定义,切记使用自定义请UseCustomHPSD返回true
MUDEVELOPERMODE_API void CustomHPSD(BYTE btType,int ScreenX, int ScreenY, float Width, BYTE LifeProgress)
{
	if (btType == 0)	//怪物的血条
	{
		EnableAlphaTest(true);
		glColor4f ( 0.f, 0.f, 0.f, 0.5f );
		RenderColor ( (float)(ScreenX+1), (float)(ScreenY+1), Width+4.f, 5.f );

		if(EnableAlphaBlend)	EnableAlphaBlend();
		glColor3f ( 0.2f, 0.0f, 0.0f );
		RenderColor ( (float)ScreenX, (float)ScreenY, Width+4.f, 5.f );

		glColor3f ( 50.f/255.f, 10/255.f, 0.f );
		RenderColor ( (float)(ScreenX+2), (float)(ScreenY+2), Width, 1.f );
		glColor3f ( 250.f/255.f, 10/255.f, 0.f );

		for ( int k=0; k<LifeProgress; ++k ) 
		{
			RenderColor ( (float)(ScreenX+2+(k*4)), (float)(ScreenY+2), 3.f, 2.f );
		}
	}
	else if (btType == 1)	//组队时候角色的血条
	{
		EnableAlphaTest(true);
		glColor4f ( 0.f, 0.f, 0.f, 0.5f );
		RenderColor ( (float)(ScreenX+1), (float)(ScreenY+1), Width+4.f, 5.f );

		if(EnableAlphaBlend)	EnableAlphaBlend();
		glColor3f ( 0.2f, 0.0f, 0.0f );
		RenderColor ( (float)ScreenX, (float)ScreenY, Width+4.f, 5.f );

		glColor3f ( 50.f/255.f, 10/255.f, 0.f );
		RenderColor ( (float)(ScreenX+2), (float)(ScreenY+2), Width, 1.f );

		glColor3f ( 250.f/255.f, 10/255.f, 0.f );
		for ( int k=0; k<LifeProgress; ++k )   //  
		{
			RenderColor ( (float)(ScreenX+2+(k*4)), (float)(ScreenY+2), 3.f, 2.f );
		}
	}
	else if (btType == 2)	//非组队时候角色的血条
	{
		EnableAlphaTest(true);
		glColor4f ( 0.f, 0.f, 0.f, 0.5f );
		RenderColor ( (float)(ScreenX+1), (float)(ScreenY+1), Width+4.f, 5.f );

		if(EnableAlphaBlend)	EnableAlphaBlend();
		glColor3f(0.0, 0.2, 0.0);
		RenderColor ( (float)ScreenX, (float)ScreenY, Width+4.f, 5.f );

		glColor3f(0.0,0.19607843, 0.039215688);
		RenderColor ( (float)(ScreenX+2), (float)(ScreenY+2), Width, 1.f );

		glColor3f(0.0, 0.98039216, 0.039215688);

		for ( int k=0; k<LifeProgress; ++k ) 
		{
			RenderColor ( (float)(ScreenX+2+(k*4)), (float)(ScreenY+2), 3.f, 2.f );
		}
	}
	else if (btType == 3)	//角色的SD血条
	{
		EnableAlphaTest (true);
		glColor4f ( 0.f, 0.f, 0.f, 0.5f );
		RenderColor ( (float)(ScreenX+1), (float)(ScreenY+1), Width+4.f, 5.f );//底色

		if(EnableAlphaBlend)	EnableAlphaBlend();

		glColor3f((float)0xA1/(float)255, (float)0x9b/(float)255, (float)0x21/(float)255);

		for ( int k=0; k<LifeProgress; ++k ) 
		{
			RenderColor ( (float)(ScreenX+2+(k*4)), (float)(ScreenY+2), 3.f, 2.f );
		}
	}
}



