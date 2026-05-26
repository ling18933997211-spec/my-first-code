#include "stdafx.h"
#include "NewUISystem.h"
#include "UIRenderText.h"
#include "NewUIWidgetTestSystem.h"

CNewUIWidgetTestSystem *g_pNewUIWidgetTestSystem = NULL;

CNewUIWidgetTestSystem::CNewUIWidgetTestSystem()
{
	m_pNewUIMng = NULL;
	m_pNewUI3DRenderMng = NULL;
	m_Pos.x = m_Pos.y = 0;
	m_pShowItem2 = NULL;
}

CNewUIWidgetTestSystem::~CNewUIWidgetTestSystem()
{
	Release();
}
bool CNewUIWidgetTestSystem::Create(CNewUIManager* pNewUIMng,CNewUI3DRenderMng* pNewUI3DRenderMng, void *pData,bool bUse3D)
{
	if( NULL == pNewUIMng )
		return false;
	//printf("CNewUIWidgetTestSystem::Create\n");
	m_bUse3D = bUse3D;
	m_pNewUIMng = pNewUIMng;
	m_pNewUIMng->AddUIObj(INTERFACE_CUSTOM_UI_TEST1, this);
	if (m_bUse3D)
	{
		m_pNewUI3DRenderMng = pNewUI3DRenderMng;
		m_pNewUI3DRenderMng->Add3DRenderObj(this, INVENTORY_CAMERA_Z_ORDER);
	}
	//
	m_pData = pData;
	//
	SetSize();
	//
	LoadImages();
	//
	InitStr();//初始化各种文字
	InitWidgets();//初始化控件
	//
	m_ShowItem.Init();//数据初始化
	//m_ShowItem.Type = ITEMGET(0,19);//设置一个物品
	m_ShowItem.Type = ITEMGET(12,15);//设置一个物品
	m_ShowItem.Durability = 30;
	char chItemData[MAX_ITEMDBBYTE*2+1] = {0};
	strcpy(chItemData,"13FFFFFFFFFCB97F0000003F3F3F3F00200020000000000000");//通过GM工具获取 Hex:13FFFFFFFFFCB97F0000003F3F3F3F00200020000000000000
	BYTE ItemData[MAX_ITEMDBBYTE]={0};
	StrToHex(chItemData,ItemData);//转换为16进制数据
	m_pShowItem2 = MngCreateItem(ItemData);//每次使用MngCreateItem创建物品后,不使用此物品后一定要配套使用MngDeleteItem删除,防止内存泄漏
	//
	//根据头衔的实际情况来设置
	m_stLogoData.Clear();
	m_stLogoData.m_LogoSizeX = 180;
	m_stLogoData.m_LogoSizeY = 60;
	m_stLogoData.bt_LogoRowCnt = 5;
	m_stLogoData.bt_LogoCnt = 13;
	m_stLogoData.bt_LogoSpeed = 3;
	m_stLogoData.iTexture = BITMAP_VIP_LOGO_TEST;
	//
	Show(false);

	return true;
}
void CNewUIWidgetTestSystem::LoadImages()
{

}
void CNewUIWidgetTestSystem::UnloadImages()
{

}
void CNewUIWidgetTestSystem::Release()
{
	UnloadImages();

	if(m_pNewUIMng)
	{
		m_pNewUIMng->RemoveUIObj( this );
		m_pNewUIMng = NULL;
	}
	if(m_bUse3D && m_pNewUI3DRenderMng)
	{
		m_pNewUI3DRenderMng->DeleteUI2DEffectObject(UI2DEffectCallback);
		m_pNewUI3DRenderMng->Remove3DRenderObj(this);
		m_pNewUI3DRenderMng = NULL;
	}

	//一定要使用这个删除数据,如果要经常创建新的物品,那么不要等最后再删,而是用完后就要调用删除数据,防止内存泄漏
	if (m_pShowItem2)
	{
		MngDeleteItem(m_pShowItem2);
	}
}
//设置UI的起始位置
void CNewUIWidgetTestSystem::SetSize()
{
	m_fHeight = MAIN_HEIGHT;
	int y = 50;//起始的y坐标
	SetPos((640/2)-(MAIN_WIDTH/2), y);//640是指整个窗口的宽度
}
void CNewUIWidgetTestSystem::SetPos(int x, int y)
{
	m_Pos.x = x;
	m_Pos.y = y;
}
BOOL CNewUIWidgetTestSystem::InRect(int x,int y)
{
	if(x >= m_Pos.x && (x < m_Pos.x + MAIN_WIDTH) && y >= m_Pos.y && (y < m_Pos.y + MAIN_HEIGHT))
		return TRUE;
	return FALSE;
}
void CNewUIWidgetTestSystem::InitStr()
{
	//标题
	m_strText[0] = "测试UI";

	//Tab
	m_strText[1] = "控件1";
	m_strText[2] = "控件2";
	m_strText[3] = "控件3";

	//弹窗文字
	m_strText[4] = "弹窗测试";

	//Button
	m_strText[5] = "关闭";
	m_strText[6] = "弹窗测试1";
	m_strText[7] = "弹窗测试2";
	m_strText[8] = "弹窗测试3";
	m_strText[9] = "点是禁用弹窗测试1,点取消恢复弹窗测试1";
	m_strText[10] = "选项1";
	m_strText[11] = "选项2";
	m_strText[12] = "选项3";

	m_strText[13] = "法师按钮";
	m_strText[14] = "战士按钮";
	m_strText[15] = "弓箭按钮";
	m_strText[16] = "魔剑按钮";
	m_strText[17] = "圣导按钮";
	m_strText[18] = "召唤按钮";
	m_strText[19] = "格斗按钮";

	m_strText[20] = "按钮禁用";
	m_strText[21] = "按钮按下特效";
	m_strText[22] = "按钮字体改变";
	m_strText[23] = "按钮文字颜色改变";

	m_strText[25] = "按钮测试";
	m_strText[26] = "通讯测试";

	//文字
	m_strText[40] = "控件测试说明";
	m_strText[41] = "几个标签栏作用不同,请仔细查看";
	m_strText[42] = "第一标签栏主要是文字和弹窗";
	m_strText[43] = "第二标签栏主要是按钮";
	m_strText[44] = "第三标签栏主要是物品显示";
	m_strText[45] = "第四标签栏主要角色模型显示";
	m_strText[46] = "----测试文字1----";
	m_strText[47] = "----测试文字2----";
	m_strText[46] = "----测试文字3----";
	m_strText[47] = "----测试文字4----";
	m_strText[48] = "----测试文字5----";
	m_strText[49] = "----测试文字6----";

	//文本框
	m_strText[50] = "这个文字和数字都可以输入";

	m_strText[60] = "背包中玛雅宝石的数量是 %d 个";

	m_strText[61] = "封包类型是0x%X,数据是[%d-%d-%d-%d]";

	m_strText[62] = "控件4";
}
void CNewUIWidgetTestSystem::InitWidgets()
{
	//TAB
	list<unicode::t_string> ltext;ltext.clear();
	ltext.push_back(GetStr(1));		// 
	ltext.push_back(GetStr(2));		// 
	ltext.push_back(GetStr(3));		// 
	ltext.push_back(GetStr(62));		// 

	m_BtnTab.CreateRadioGroup( ltext.size(), gstClientData.Image_Btn_Tab_Type2 );
	m_BtnTab.ChangeRadioText( ltext );
	//m_BtnTab.ChangeRadioButtonInfo( true, m_Pos.x+10.f, m_Pos.y+31.f, BUTTON_TAB_TYPE1_WIDTH, BUTTON_TAB_TYPE1_HEIGHT );//宽的TAB
	m_BtnTab.ChangeRadioButtonInfo( true, m_Pos.x+10.f, m_Pos.y+31.f, BUTTON_TAB_TYPE2_WIDTH, BUTTON_TAB_TYPE2_HEIGHT );//窄的TAB
	m_iNumCurOpenTab = TAB_TYPE1;
	m_BtnTab.ChangeFrame(m_iNumCurOpenTab);
	
	//文本输入框
	//只能输入数字,长度是10
	this->AddTextInputMap(m_Pos.x+65+3, m_Pos.y+280, 54, 14, 10, UIOPTION_NUMBERONLY, TEXT("0"), TEXT_INPUT_VALUE); //
	this->SetInputBoxText(TEXT_INPUT_VALUE,"1234567890");
	this->AddTextInputMap(m_Pos.x+65+3, m_Pos.y+300, 54, 14, 10, UIOPTION_NUMBERONLY, TEXT("0"), TEXT_INPUT_VALUE2); //
	this->SetInputBoxText(TEXT_INPUT_VALUE2,GetStr(50));

	//文字列表
	this->m_SmallListBox.ClearText();
	this->m_SmallListBox.Create(m_Pos.x+2+8,m_Pos.y+83,186-16, 0, 5,Color4f(255,255,255,255),Color4f(0,0,0,0),Color4f(0,0,0,0));//186
	this->m_SmallListBox.Show(true);
	this->m_SmallListBox.SetClickClose(false);//选中不关闭
	this->m_SmallListBox.SetSelectedTextBlod(false);//选中不加粗
	for (int i= 41;i<=49;i++)
	{
		this->m_SmallListBox.AddText(GetStr(i),0);
	}
	//Button
	AddButtonMap(gstClientData.Image_Btn_Close, m_Pos.x+158, m_Pos.y , 36, 29, false, false, false, false, false,0,"", GetStr(5), BUTTON_EXIT); // "关闭" 
	//
	AddButtonMap(gstClientData.Image_Btn_Small, m_Pos.x+22, m_Pos.y+170, BUTTON_SMALL_EMPTY_WIDTH, BUTTON_SMALL_EMPTY_HEIGHT, 
		true, false, false, false, true,Color4f(255,255,255,255), GetStr(6), "", BUTTON_MESSAGEBOX1); // "弹窗测试1" 
	AddButtonMap(gstClientData.Image_Btn_Small, m_Pos.x+22+85, m_Pos.y+170, BUTTON_SMALL_EMPTY_WIDTH, BUTTON_SMALL_EMPTY_HEIGHT, 
		true, false, false, false, true,Color4f(255,255,255,255), GetStr(7), "", BUTTON_MESSAGEBOX2); // "弹窗测试2" 
	AddButtonMap(gstClientData.Image_Btn_Small, m_Pos.x+22+42, m_Pos.y+220, BUTTON_SMALL_EMPTY_WIDTH, BUTTON_SMALL_EMPTY_HEIGHT, 
		true, false, false, false, true,Color4f(255,255,255,255), GetStr(8), "", BUTTON_MESSAGEBOX3); // "弹窗测试3" 
	//BUTTON 不同的职业不同的按钮 第二页使用
	for (int i =CLASS_WIZARD;i<=CLASS_BASE_MAX;i++)
	{
		AddButtonMap(gstClientData.Image_Btn_Normal, m_Pos.x+41, m_Pos.y+80, BUTTON_EMPTY_WIDTH, BUTTON_EMPTY_HEIGHT, 
			true, false, false, false, true,Color4f(255,255,255,255), GetStr(13+i), "", BUTTON_JOB_0+i); // "" 
		AddButtonMapByClass(i,BUTTON_JOB_0+i);
	}	  
	AddButtonMap(gstClientData.Image_Btn_Small, m_Pos.x+110, m_Pos.y+143, BUTTON_SMALL_EMPTY_WIDTH, BUTTON_SMALL_EMPTY_HEIGHT, 
		true, false, false, false, true,Color4f(255,255,255,255), GetStr(25), "", BUTTON_CHECKBOX_TEST); // 

	AddButtonMap(gstClientData.Image_Btn_Small, m_Pos.x+65 ,m_Pos.y+240, BUTTON_SMALL_EMPTY_WIDTH, BUTTON_SMALL_EMPTY_HEIGHT, 
		true, false, false, false, true,Color4f(255,255,255,255), GetStr(26), "", BUTTON_SOCKET_TEST); // 
	    
	//OptionButton 第二页使用
	AddOptionButtonMapInGroup(gstClientData.Image_Option_Button, m_Pos.x+10, m_Pos.y+55, BUTTON_OPTION_WIDTH, BUTTON_OPTION_HEIGHT, 3, OPTION_BUTTON_TEST);
	AddOptionButtonMap(0,0,0,GetStr(10),OPTION_BUTTON_TEST);	// 
	AddOptionButtonMap(1,65,0,GetStr(11),OPTION_BUTTON_TEST);	// 
	AddOptionButtonMap(2,130,0,GetStr(12),OPTION_BUTTON_TEST);	// 
	SetOptionButtonValue(OPTION_BUTTON_TEST, 2);//默认选中序号为2的选项
	//GetOptionButtonValue(OPTION_BUTTON_TEST);//这个是获取哪个选项被选中了

	//checkbox 第二页使用
	for (int i =CHECK_BOX_TYPE2_BEGIN;i<=CHECK_BOX_TYPE2_END;i++)
	{
		AddCheckBoxMap(gstClientData.Image_CheckBox, m_Pos.x+10, m_Pos.y+120+i*20, BUTTON_CHECKBOX_WIDTH, BUTTON_CHECKBOX_HEIGHT, GetStr(20+i), CHECK_BOX_BUTTON_TEST1+i);
	}
	
	//combox 第二页使用
	DWORD TextColor = Color4f(0,0,0,255);
	DWORD BackColor = Color4f(0xD0,0xD0,0xD0,255);
	DWORD SelectColor = Color4f(255,255,255,255);

	this->AddComoboxMap(m_Pos.x+65, m_Pos.y+210,CNewUIComboBox::COMOBOOBX_TYPE_NOMARL,4,TextColor,BackColor,SelectColor,COMOBO_BOX_TEST);
	AddComoboxInitTextData("选项1",1,COMOBO_BOX_TEST);
	char szTemp[MAX_PATH] = {0};
	for (int i = 1;i <= 10;i++)
	{
		sprintf(szTemp,"选项%d",i);
		AddComoboxTextData(szTemp,i,COMOBO_BOX_TEST);
	}
}
void CNewUIWidgetTestSystem::UpdateWidgets()
{

}
//////////////////////////////////////////////////////////////////////////
bool CNewUIWidgetTestSystem::UpdateMouseEvent()
{
	//TAB控件
	int iNumCurOpenTab = m_BtnTab.UpdateMouseEvent();
	if( (iNumCurOpenTab != RADIOGROUPEVENT_NONE) && (m_iNumCurOpenTab != iNumCurOpenTab) )
	{
		m_iNumCurOpenTab = iNumCurOpenTab;
		if (m_iNumCurOpenTab == TAB_TYPE4)//切换TAB的时候获取角色信息
		{
			if (ReqCharacterViewInfo && GetHeroData && m_bReceiveViewData ==false) //申请获取角色信息
			{
				stHeroData* pstData = GetHeroData();
				ReqCharacterViewInfo(pstData->chName);//获取自己的信息
			}
		}
	}
	
	
	if (m_iNumCurOpenTab == TAB_TYPE1)//
	{
		//输入栏
		MapTextInputBox::iterator iterInputBoxMap;
		for(iterInputBoxMap = m_mapTextInputBox.begin(); iterInputBoxMap != m_mapTextInputBox.end(); ++iterInputBoxMap)
		{
			if (iterInputBoxMap->first >= TEXT_INPUT_VALUE && iterInputBoxMap->first <= TEXT_INPUT_VALUE2)
			{
				CUITextInputBox* pTextInputBox = iterInputBoxMap->second;
				if(pTextInputBox->HaveFocus() && GetRelatedWnd() != pTextInputBox->GetHandle())
				{
					SetRelatedWnd(pTextInputBox->GetHandle());
				}

				if(IsPress(VK_LBUTTON) 
					&& CheckMouseIn(pTextInputBox->GetPosition_x(), pTextInputBox->GetPosition_y(), pTextInputBox->GetWidth(), pTextInputBox->GetHeight()) == false )
				{
					SetFocus(g_hWnd);
				}

				pTextInputBox->DoAction();

				if(GetRelatedWnd() != g_hWnd)
				{
					SetRelatedWnd(g_hWnd);
				}
			}
		}

		//Button控件
		MapButton::iterator iterButtonMap;
		for(iterButtonMap = this->m_mapButton.begin(); iterButtonMap != this->m_mapButton.end(); ++iterButtonMap)
		{
			bool  bUpateMouseEvent = NULL;

			if (iterButtonMap->first ==BUTTON_EXIT)
			{
				bUpateMouseEvent = iterButtonMap->second->UpdateMouseEvent();
				if (bUpateMouseEvent)
				{
					CNewUISystem::Hide(INTERFACE_CUSTOM_UI_TEST1);
					return false;
				}
			}
			else if (iterButtonMap->first >= BUTTON_MESSAGEBOX1 && iterButtonMap->first <= BUTTON_MESSAGEBOX3)//弹窗测试按钮
			{
				bUpateMouseEvent = iterButtonMap->second->UpdateMouseEvent();
				if (bUpateMouseEvent)
				{
					if (BUTTON_MESSAGEBOX1 == iterButtonMap->first )
					{
						unicode::t_string strMsgbox = GetStr(4);
						unicode::t_string strMsgbox2 = ""; 
						CustomSetCommonMessageBox(MSGBOX_COMMON_TYPE_OK,strMsgbox,strMsgbox2,strMsgbox2,MSGBOX_FONT_NORMAL,eGold);
					}
					else if (BUTTON_MESSAGEBOX2 == iterButtonMap->first )
					{
						char csTemp[60]={0};char csTemp2[60]={0};
						this->GetInputBoxText(TEXT_INPUT_VALUE,csTemp);
						sprintf(csTemp2,"输入框的数字是:%s",csTemp);
						unicode::t_string strMsgbox = csTemp2;
						this->GetInputBoxText(TEXT_INPUT_VALUE2,csTemp);
						sprintf(csTemp2,"输入框的文本是:%s",csTemp);
						unicode::t_string strMsgbox2 = csTemp2;
						unicode::t_string strMsgbox3 = ""; 
						CustomSetCommonMessageBox(MSGBOX_COMMON_TYPE_OK,strMsgbox,strMsgbox2,strMsgbox3,MSGBOX_FONT_NORMAL,eGold);
					}
					else if (BUTTON_MESSAGEBOX3 == iterButtonMap->first )
					{
						unicode::t_string strMsgbox = GetStr(9);
						unicode::t_string strMsgbox2 = ""; 
						CustomSetCommonMessageBox(MSGBOX_COMMON_TYPE_OKCANCEL,strMsgbox,strMsgbox2,strMsgbox2,MSGBOX_FONT_NORMAL,eGold,
							&CNewUIWidgetTestSystem::MessageBoxOK,(void*)123,&CNewUIWidgetTestSystem::MessageBoxCancel,(void*)321);
					}
				}
			}
		}
		//文字列表
		this->m_SmallListBox.UpdateMouseEvent();
	}	
	else if (m_iNumCurOpenTab == TAB_TYPE2)//
	{
		//单选框
		MapOptionButtonGroup::iterator iterOptionButtonGroupMap;
		for(iterOptionButtonGroupMap = m_mapOptionButtonGroup.begin() ;iterOptionButtonGroupMap != m_mapOptionButtonGroup.end(); ++iterOptionButtonGroupMap)
		{
			if(iterOptionButtonGroupMap->first == OPTION_BUTTON_TEST)
			{
				iterOptionButtonGroupMap->second->UpdateMouseEvent();
			}			
		}

		//根据职业设置的按钮
		MapButton::iterator iterButtonMap;
		for(iterButtonMap = m_mapButtonByClass[m_iMyClass].begin(); iterButtonMap != m_mapButtonByClass[m_iMyClass].end(); ++iterButtonMap)
		{
			if (iterButtonMap->first >= BUTTON_JOB_0 && iterButtonMap->first <= BUTTON_JOB_6)
			{
				bool bUpateMouseEvent = iterButtonMap->second->UpdateMouseEvent();
				if (iterButtonMap->first == BUTTON_JOB_0)//按下的是法师职业按钮,自行设置触发后的行为
				{
				}
				else if (iterButtonMap->first == BUTTON_JOB_1)//按下的是战士职业按钮,自行设置触发后的行为
				{
				}

			}	
		}

		//checkbox控件
		MapCheckBox::iterator iterCheckBoxMap;
		for(iterCheckBoxMap = this->m_mapCheckBox.begin(); iterCheckBoxMap != this->m_mapCheckBox.end(); ++iterCheckBoxMap)
		{
			bool bUpateMouseEvent = iterCheckBoxMap->second->UpdateMouseEvent();

			if (bUpateMouseEvent)
			{
				CNewUIButton * pUIButton = g_pNewUIWidgetTestSystem->GetButtonObj(BUTTON_CHECKBOX_TEST);
				switch(iterCheckBoxMap->first)
				{
				case CHECK_BOX_BUTTON_TEST1:
					{
						if (pUIButton)
						{
							if (iterCheckBoxMap->second->IsSelected())
							{
								pUIButton->Lock();//
								pUIButton->ChangeTextColor(_ARGB(0XFF,150,150,150));
							}
							else
							{
								pUIButton->UnLock();//
								pUIButton->ChangeTextColor(_ARGB(255,255,255,255));
							}
						}
					}
					break;
				case CHECK_BOX_BUTTON_TEST2:
					{
						if (pUIButton)
						{
							if (iterCheckBoxMap->second->IsSelected())
							{
								pUIButton->ChangeButtonImgState(false, -1, false, false, true);
							}
							else
							{
								pUIButton->ChangeButtonImgState(false, -1, false, false, false);
							}
						}
					}
					break;
				case CHECK_BOX_BUTTON_TEST3:
					{
						if (pUIButton)
						{
							if (iterCheckBoxMap->second->IsSelected())
							{
								pUIButton->SetFont(g_hFont);
							}
							else
							{
								pUIButton->SetFont(g_hFontBold);
							}
						}
					}
					break;
				case CHECK_BOX_BUTTON_TEST4:
					{
						if (pUIButton)
						{
							if (iterCheckBoxMap->second->IsSelected())
							{
								pUIButton->ChangeTextColor(_ARGB(0XFF,255,0,0));
							}
							else
							{
								pUIButton->ChangeTextColor(_ARGB(255,255,255,255));
							}
						}
					}
					break;
				}
			}
		}

		//普通按钮
		//MapButton::iterator iterButtonMap;
		for(iterButtonMap = this->m_mapButton.begin(); iterButtonMap != this->m_mapButton.end(); ++iterButtonMap)
		{
			bool  bUpateMouseEvent = NULL;

			if (iterButtonMap->first ==BUTTON_EXIT)
			{
				bUpateMouseEvent = iterButtonMap->second->UpdateMouseEvent();
				if (bUpateMouseEvent)
				{
					CNewUISystem::Hide(INTERFACE_CUSTOM_UI_TEST1);
					return false;
				}
			}
			else if (iterButtonMap->first ==BUTTON_CHECKBOX_TEST)
			{
				bUpateMouseEvent = iterButtonMap->second->UpdateMouseEvent();
				if (bUpateMouseEvent)
				{
					CNewUIComboBox *tCNewUIComboBox = this->GetComboBoxObj(COMOBO_BOX_TEST);

					char csTemp[60]={0};char csTemp2[60]={0};
					sprintf(csTemp,"combobox选中行文字:%s",tCNewUIComboBox->GetTextData()->strName.c_str());
					sprintf(csTemp2,"combobox选中行数据:%d",tCNewUIComboBox->GetTextData()->iValue);
					unicode::t_string strMsgbox = csTemp;
					unicode::t_string strMsgbox1 = csTemp2;
					unicode::t_string strMsgbox2 = ""; 
					CustomSetCommonMessageBox(MSGBOX_COMMON_TYPE_OK,strMsgbox,strMsgbox1,strMsgbox2,MSGBOX_FONT_NORMAL,eGold);
				}
			}
			else if (iterButtonMap->first ==BUTTON_SOCKET_TEST)
			{
				bUpateMouseEvent = iterButtonMap->second->UpdateMouseEvent();
				if (bUpateMouseEvent)
				{
					PMSG_TEST_REQ pMsg = {0};
					pMsg.h.set((LPBYTE)&pMsg,0xBE,0x00,sizeof(pMsg));
					pMsg.Data[0] = 1;//4个测试数据
					pMsg.Data[1] = 2;
					pMsg.Data[2] = 3;
					pMsg.Data[3] = 4;

					SocketInit();//封包初始化 默认0xC1 0xXX 0XCE 开头
					SocketAddData(&pMsg.h.subcode,sizeof(pMsg.h.subcode));//加入数据
					SocketAddData(&pMsg.Data,sizeof(pMsg.Data));
					SocketSend();//发送封包到服务器端
				}
			}
		}

		//combox检测
		MapComboBox::iterator iterComoboBoxMap;
		for(iterComoboBoxMap = this->m_mapComboBox.begin() ;iterComoboBoxMap != this->m_mapComboBox.end(); ++iterComoboBoxMap)
		{
			if(iterComoboBoxMap->first == COMOBO_BOX_TEST)
			{
				BOOL MouseIn = iterComoboBoxMap->second->UpdateMouseInList();
				iterComoboBoxMap->second->UpdateMouseEvent();//放到下面来,不影响上面
				if (MouseIn)//这样就只会操作一个combobox不会影响其他的
				{
					break;
				}
			}
		}
	}
	else if (m_iNumCurOpenTab == TAB_TYPE3)//
	{
		//普通按钮
		MapButton::iterator iterButtonMap;
		for(iterButtonMap = this->m_mapButton.begin(); iterButtonMap != this->m_mapButton.end(); ++iterButtonMap)
		{
			bool  bUpateMouseEvent = NULL;

			if (iterButtonMap->first ==BUTTON_EXIT)
			{
				bUpateMouseEvent = iterButtonMap->second->UpdateMouseEvent();
				if (bUpateMouseEvent)
				{
					CNewUISystem::Hide(INTERFACE_CUSTOM_UI_TEST1);
					return false;
				}
			}
		}

	}
	else if (m_iNumCurOpenTab == TAB_TYPE4)//
	{
		//普通按钮
		MapButton::iterator iterButtonMap;
		for(iterButtonMap = this->m_mapButton.begin(); iterButtonMap != this->m_mapButton.end(); ++iterButtonMap)
		{
			bool  bUpateMouseEvent = NULL;

			if (iterButtonMap->first ==BUTTON_EXIT)
			{
				bUpateMouseEvent = iterButtonMap->second->UpdateMouseEvent();
				if (bUpateMouseEvent)
				{
					CNewUISystem::Hide(INTERFACE_CUSTOM_UI_TEST1);
					return false;
				}
			}
		}
		if(m_bReceiveViewData && ModelViewUpdateMouseEvent)	ModelViewUpdateMouseEvent();

	}

	//鼠标在UI范围的设置
	if(CheckMouseIn(m_Pos.x, m_Pos.y, MAIN_WIDTH, m_fHeight) == true)
	{
		if(IsPress(VK_RBUTTON))
		{
			ResetMouseRButton();
			return false;
		}

		if(IsNone(VK_LBUTTON) == false)
		{
			return false;
		}
		return false;//只要鼠标在窗口范围内返回false那么就不会触发其他窗口的鼠标动作
	}
	else
	{
		//在界面外屏蔽鼠标左键,这样没法走动 
		//ResetMouseLButton();//屏蔽用UpdateSendMoveInterface函数,设置走动后关闭窗口
	}
	return true;// 继续调用其他窗口中的此函数 [3/20/2026 Hugo]
}

bool CNewUIWidgetTestSystem::UpdateKeyEvent()
{
	if(CNewUISystem::IsVisible(INTERFACE_CUSTOM_UI_TEST1) == true)
	{
		if(IsPress(VK_ESCAPE) == true)
		{
			CNewUISystem::Hide(INTERFACE_CUSTOM_UI_TEST1);
			PlayBuffer(SOUND_CLICK01,0,0);
			return false;
		}
	}

	return true;
}

bool CNewUIWidgetTestSystem::Update()
{
	return true;
}

bool CNewUIWidgetTestSystem::Render()
{
	EnableAlphaTest(true);

	glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

	RenderFrame();//UI框架
	RenderContents();//部分文字
	RenderWidgets();//各种控件

	DisableAlphaBlend();

	if(m_pNewUI3DRenderMng)
	{
		this->m_pNewUI3DRenderMng->RenderUI2DEffect(INVENTORY_CAMERA_Z_ORDER,	UI2DEffectCallback, this, 0, 0);
	}
	return true;
}

float CNewUIWidgetTestSystem::GetLayerDepth()	//. 10.5f
{
	return 4.55;	
	//return 6.2f;//显示地图什么的是4.3f 聊天的是6.1和6.2f 原本设置的是6.2 背包是4.2,显示物品属性的是5.5
}
//初始化
void CNewUIWidgetTestSystem::OpeningProcess()
{
	if (GetHeroData)//设置角色
	{
		stHeroData* stData = GetHeroData();
		if (stData)
		{
			m_iMyClass = stData->btBaseClass;
			//printf("职业是 %d\n",m_iMyClass);
		}
	}

	m_iNumCurOpenTab = TAB_TYPE1;
	m_BtnTab.ChangeFrame(m_iNumCurOpenTab);
	//
	this->SetInputBoxText(TEXT_INPUT_VALUE,"1234567890");
	this->SetInputBoxText(TEXT_INPUT_VALUE2,GetStr(50));
	//
	m_bReceiveViewData = false;
}

void CNewUIWidgetTestSystem::ClosingProcess()
{
	SendExitNpc();
	//关闭NPC界面后必须要发送的封包,不然会导致无法使用各种功能,这个是和CustomSetIfState配套的,取消之前设置的各种状态. 如果是非NPC的UI互动就不要用这个,避免把交易或者合成NPC配套的IfState给去掉导致复制
	//SendExitNpc和GS那边的CustomSetIfState是配对的,不能单独使用
}
//显示模型的地方
void CNewUIWidgetTestSystem::Render3D()
{
	if (m_iNumCurOpenTab == TAB_TYPE3)
	{
		const CItemScriptData* pData = m_ShowItem.GetScriptData();
		CItem_ *pItem = &m_ShowItem;
		int iPosX = this->m_Pos.x+ITEM_BOX_X;
		int iPosY = this->m_Pos.y+ITEM_BOX_Y;
		int ItemWidth = pData->m_byWidth*15;
		int ItemHeight = pData->m_byHeight*15;
		iPosX += (ITEM_SIZE-ItemWidth)/2;
		iPosY += (ITEM_SIZE-ItemHeight)/2;
		glColor4f(1.f, 1.f, 1.f, 1.f);
		RenderItem3D(iPosX, iPosY, ItemWidth, ItemHeight, pItem->Type, pItem->Level, pItem->Option1, pItem->ExtOption, false, -1, -1, pItem->m_btWingCoreType,pItem->m_btWingCoreLV, &pItem->m_stModelAction,true);
		//另一个类型的物品
		if (m_pShowItem2)
		{
			pData = m_pShowItem2->GetScriptData();
			pItem = m_pShowItem2;
			iPosX = this->m_Pos.x+ITEM_BOX2_X;
			iPosY = this->m_Pos.y+ITEM_BOX2_Y;
			ItemWidth = pData->m_byWidth*15;
			ItemHeight = pData->m_byHeight*15;
			iPosX += (ITEM_SIZE-ItemWidth)/2;
			iPosY += (ITEM_SIZE-ItemHeight)/2;
			glColor4f(1.f, 1.f, 1.f, 1.f);
			RenderItem3D(iPosX, iPosY, ItemWidth, ItemHeight, pItem->Type, pItem->Level, pItem->Option1, pItem->ExtOption, false, -1, -1, pItem->m_btWingCoreType,pItem->m_btWingCoreLV, &pItem->m_stModelAction,true);
		}
	}
}
//显示物品数量和物品属性介绍的地方
void CNewUIWidgetTestSystem::UI2DEffectCallback(LPVOID pClass, DWORD dwParamA, DWORD dwParamB)
{
	if (pClass)
	{
		CNewUIWidgetTestSystem *This = (CNewUIWidgetTestSystem*)pClass;
		if (This->m_iNumCurOpenTab == TAB_TYPE3)
		{
			This->RenderNumberOfItem();
			This->RenderToolTips();
		}
	}
}
//显示物品数量
void CNewUIWidgetTestSystem::RenderNumberOfItem()
{
	const CItemScriptData* pData = m_ShowItem.GetScriptData();
	CItem_ *pItem = &m_ShowItem;
	int iPosX = this->m_Pos.x+ITEM_BOX_X;
	int iPosY = this->m_Pos.y+ITEM_BOX_Y;
	int ItemWidth = pData->m_byWidth*15;
	int ItemHeight = pData->m_byHeight*15;
	iPosX += (ITEM_SIZE-ItemWidth)/2;
	iPosY += (ITEM_SIZE-ItemHeight)/2;

	POINT ThisPos;
	ThisPos.x  = iPosX;
	ThisPos.y = iPosY;
	::RenderNumberOfItem(ThisPos,pItem,3,-5,15.0,0.9,false);
	
	//m_pShowItem2 不是可叠加的物品,所以不设置显示了
}
//显示物品属性
void CNewUIWidgetTestSystem::RenderToolTips()
{
	const CItemScriptData* pData = m_ShowItem.GetScriptData();
	CItem_ *pItem = &m_ShowItem;
	int iPosX = this->m_Pos.x+ITEM_BOX_X;
	int iPosY = this->m_Pos.y+ITEM_BOX_Y;
	int ItemWidth = pData->m_byWidth*15;
	int ItemHeight = pData->m_byHeight*15;
	iPosX += (ITEM_SIZE-ItemWidth)/2;
	iPosY += (ITEM_SIZE-ItemHeight)/2;

	if( (*MouseX >= iPosX && *MouseY >= iPosY) //鼠标放到道具上面
		&& (*MouseX <= (iPosX+ITEM_SIZE) && *MouseY <= (iPosY+ITEM_SIZE)) )
	{
		RenderItemTooltip(iPosX +ITEM_SIZE/2,iPosY, pItem, FALSE, 0, FALSE);
	}	

	//另一个类型的物品
	if (m_pShowItem2)
	{
		pData = m_pShowItem2->GetScriptData();
		pItem = m_pShowItem2;
		iPosX = this->m_Pos.x+ITEM_BOX2_X;
		iPosY = this->m_Pos.y+ITEM_BOX2_Y;
		ItemWidth = pData->m_byWidth*15;
		ItemHeight = pData->m_byHeight*15;
		iPosX += (ITEM_SIZE-ItemWidth)/2;
		iPosY += (ITEM_SIZE-ItemHeight)/2;
		if( (*MouseX >= iPosX && *MouseY >= iPosY) //鼠标放到道具上面
			&& (*MouseX <= (iPosX+ITEM_SIZE) && *MouseY <= (iPosY+ITEM_SIZE)) )
		{
			RenderItemTooltip(iPosX +ITEM_SIZE/2,iPosY, pItem, FALSE, 0, FALSE);
		}	
	}
}
//////////////////////////////////////////////////////////////////////////
//显示UI框架
void CNewUIWidgetTestSystem::RenderFrame()
{
	//printf("testtestsetwstststststtstststtst---%d-%d\n",RenderImage,IMAGE_FRAME_BACK);
	float x, y;
	x = m_Pos.x;
	y = m_Pos.y;
	RenderImage(IMAGE_FRAME_BACK, x, y, MAIN_WIDTH, m_fHeight);
	RenderImage(IMAGE_FRAME_UP, x, y, FRAME_UP_WIDTH, FRAME_UP_HEIGHT);
	y += FRAME_UP_HEIGHT;
	int iValue = (int)m_fHeight-FRAME_UP_HEIGHT-FRAME_DOWN_HEIGHT;//去掉上面和下面获取中间的高度
	//int iCount = iValue/FRAME_MIDDLE_HEIGHT;// + ((iValue%FRAME_MIDDLE_HEIGHT)?1:0); //后面的根据实际情况选择是否增加,因为有些不是10倍数的整数
	int iCount = iValue/FRAME_MIDDLE_HEIGHT + ((iValue%FRAME_MIDDLE_HEIGHT)?1:0);
	//printf("%d-%d\n",iCount,iValue/10);
	for(int i=0; i<iCount; ++i)
	{
		RenderImage(IMAGE_FRAME_LEFT, x, y, FRAME_MIDDLE_WIDTH, FRAME_MIDDLE_HEIGHT);
		RenderImage(IMAGE_FRAME_RIGHT, x+MAIN_WIDTH-FRAME_MIDDLE_WIDTH, y, FRAME_MIDDLE_WIDTH, FRAME_MIDDLE_HEIGHT);
		y += FRAME_MIDDLE_HEIGHT;
	}
	RenderImage(IMAGE_FRAME_DWON, x, y, FRAME_DOWN_WIDTH, FRAME_DOWN_HEIGHT);
	
	//
	if (m_iNumCurOpenTab == TAB_TYPE1)
	{
		RenderImage(gstClientData.Image_Line1, x+18, m_Pos.y+77, 154.0f, 2.f);//分割线
		RenderImage(gstClientData.Image_Line2, x+1, m_Pos.y+133, 188.f, 21.f);//分割线
	}
	else if (m_iNumCurOpenTab == TAB_TYPE3)
	{
		//RenderLineTable(x+55,m_Pos.y+60,80,80);
		RenderLineTable(x+ITEM_BOX_X,m_Pos.y+ITEM_BOX_Y,ITEM_SIZE,ITEM_SIZE);
		RenderLineTable(x+ITEM_BOX2_X,m_Pos.y+ITEM_BOX2_Y,ITEM_SIZE,ITEM_SIZE);
		RenderTable(x+LOGO_TABLE_X,m_Pos.y+LOGO_TABLE_Y,LOGO_TABLE_WIDTH,LOGO_TABLE_HEIGHT);
	}
}
//显示部分文字
void CNewUIWidgetTestSystem::RenderContents()
{
	float x, y;
	x = m_Pos.x;
	y = m_Pos.y;
	CUIRenderText::RenderText(GetStr(0),x+0,y+12,190,0,g_hFontBold,eGold,Color4f(0,0,0,0),RT3_SORT_CENTER);//标题 粗体-金色-居中显示

	if (m_iNumCurOpenTab == TAB_TYPE1)
	{
		CUIRenderText::RenderText(GetStr(40),x+2,y+67,190,0,g_hFont,eWhite,Color4f(0,0,0,0),RT3_SORT_CENTER);//标题 普体-金色-居中显示

	}
	else if (m_iNumCurOpenTab == TAB_TYPE3)
	{
		char chMsg[MAX_PATH] ={0};
		sprintf(chMsg,GetStr(60),GetInvItemCount(ITEMGET(12,15),-1));//检测背包内玛雅宝石的数量
		CUIRenderText::RenderText(chMsg,x+2,y+130,190,0,g_hFont,eOrange,Color4f(0,0,0,0),RT3_SORT_CENTER);//标题 普体-金色-居中显示

	}



}
//显示各种控件
void CNewUIWidgetTestSystem::RenderWidgets()
{
	//TAB
	m_BtnTab.Render( );

	//输入栏
	if (m_iNumCurOpenTab == TAB_TYPE1)//
	{
		RenderImage(gstClientData.Image_TextInput_Type1, m_Pos.x+65, m_Pos.y+280-4, 58, 15);	//文本输入框背景
		RenderImage(gstClientData.Image_TextInput_Type1, m_Pos.x+65, m_Pos.y+300-4, 58, 15);	//文本输入框背景

		//输入框
		MapTextInputBox::iterator iterInputBoxMap;
		for(iterInputBoxMap = m_mapTextInputBox.begin(); iterInputBoxMap != m_mapTextInputBox.end(); ++iterInputBoxMap)
		{
			if (iterInputBoxMap->first >= TEXT_INPUT_VALUE && iterInputBoxMap->first <= TEXT_INPUT_VALUE2)
			{
				CUITextInputBox* pTextInputBox = iterInputBoxMap->second;
				pTextInputBox->Render();
			}	
		}

		//Button
		MapButton::iterator iterButtonMap;
		for(iterButtonMap = this->m_mapButton.begin(); iterButtonMap != this->m_mapButton.end(); ++iterButtonMap)
		{
			CNewUIButton * tButton = iterButtonMap->second;

			if (iterButtonMap->first ==BUTTON_EXIT)
			{
				iterButtonMap->second->Render();
				this->RenderButtonImageColor(tButton,eGray100); //因为关闭按钮只有2个状态,额外增加此行增加鼠标移动到上面的状态反应
			}
			else if (iterButtonMap->first >= BUTTON_MESSAGEBOX1 && iterButtonMap->first <= BUTTON_MESSAGEBOX3)//弹窗测试按钮
			{
				iterButtonMap->second->Render();
			}
		}
		//文字列表
		this->m_SmallListBox.Render();
	}
	else if (m_iNumCurOpenTab == TAB_TYPE2)//
	{
		//单选框
		MapOptionButtonGroup::iterator iterOptionButtonGroupMap;
		for(iterOptionButtonGroupMap = m_mapOptionButtonGroup.begin() ;iterOptionButtonGroupMap != m_mapOptionButtonGroup.end(); ++iterOptionButtonGroupMap)
		{
			if(iterOptionButtonGroupMap->first == OPTION_BUTTON_TEST)
			{
				iterOptionButtonGroupMap->second->Render();
			}			
		}

		//根据职业设置的按钮
		MapButton::iterator iterButtonMap;
		for(iterButtonMap = m_mapButtonByClass[m_iMyClass].begin(); iterButtonMap != m_mapButtonByClass[m_iMyClass].end(); ++iterButtonMap)
		{
			if (iterButtonMap->first >= BUTTON_JOB_0 && iterButtonMap->first <= BUTTON_JOB_6)
			{
				iterButtonMap->second->Render();
			}	
		}

		//checkbox控件
		MapCheckBox::iterator iterCheckBoxMap;
		for(iterCheckBoxMap = this->m_mapCheckBox.begin(); iterCheckBoxMap != this->m_mapCheckBox.end(); ++iterCheckBoxMap)
		{
			iterCheckBoxMap->second->Render();
		}

		//Button
		//MapButton::iterator iterButtonMap;
		for(iterButtonMap = this->m_mapButton.begin(); iterButtonMap != this->m_mapButton.end(); ++iterButtonMap)
		{
			CNewUIButton * tButton = iterButtonMap->second;

			if (iterButtonMap->first ==BUTTON_EXIT)
			{
				iterButtonMap->second->Render();
				this->RenderButtonImageColor(tButton,eGray100); //因为关闭按钮只有2个状态,额外增加此行增加鼠标移动到上面的状态反应
			}
			else if (iterButtonMap->first == BUTTON_CHECKBOX_TEST)//弹窗测试按钮
			{
				iterButtonMap->second->Render();
			}
			else if (iterButtonMap->first ==BUTTON_SOCKET_TEST)//通讯测试
			{
				iterButtonMap->second->Render();
			}
		}

		//几个combox
		MapComboBox::iterator iterComoboBoxMap;
		for(iterComoboBoxMap = this->m_mapComboBox.begin() ;iterComoboBoxMap != this->m_mapComboBox.end(); ++iterComoboBoxMap)
		{
			if(iterComoboBoxMap->first == COMOBO_BOX_TEST)
			{
				iterComoboBoxMap->second->Render();
			}
		}
		for(iterComoboBoxMap = this->m_mapComboBox.begin() ;iterComoboBoxMap != this->m_mapComboBox.end(); ++iterComoboBoxMap)
		{
			if(iterComoboBoxMap->first == COMOBO_BOX_TEST)
			{
				iterComoboBoxMap->second->RenderList();
			}
		}

	}
	else if (m_iNumCurOpenTab == TAB_TYPE3)//
	{
		//Button
		MapButton::iterator iterButtonMap;
		for(iterButtonMap = this->m_mapButton.begin(); iterButtonMap != this->m_mapButton.end(); ++iterButtonMap)
		{
			CNewUIButton * tButton = iterButtonMap->second;

			if (iterButtonMap->first ==BUTTON_EXIT)
			{
				iterButtonMap->second->Render();
				this->RenderButtonImageColor(tButton,eGray100); //因为关闭按钮只有2个状态,额外增加此行增加鼠标移动到上面的状态反应
			}
		}

		//显示头衔
		//注意如果使用动态背景UI,那么建议bMagnify设置ture正常根据分辨率变化而变化
		//如果使用单张图片显示,那么直接用RenderImage函数即可,不需要这么复杂
		RunViewPort();//调整显示那一帧
		//为了保持头衔的大小不跟着分辨率改变,那么就要进行处理
		float fMagnifyX = (float)640/(float)*WindowWidth;
		float fMagnifyY =(float)480/(float)*WindowHeight;
		float fX = ((float)m_stLogoData.m_LogoSizeX)*fMagnifyX;
		float fY = ((float)m_stLogoData.m_LogoSizeY)*fMagnifyY;
		LogoShowSingle(&m_stLogoData,m_Pos.x+LOGO_TABLE_X+LOGO_TABLE_WIDTH/2-(int)(fX/2.0),m_Pos.y+LOGO_TABLE_Y+LOGO_TABLE_HEIGHT/2-(int)(fY/2.0),false);
	}
	else if (m_iNumCurOpenTab == TAB_TYPE4)//
	{
		//Button
		MapButton::iterator iterButtonMap;
		for(iterButtonMap = this->m_mapButton.begin(); iterButtonMap != this->m_mapButton.end(); ++iterButtonMap)
		{
			CNewUIButton * tButton = iterButtonMap->second;

			if (iterButtonMap->first ==BUTTON_EXIT)
			{
				iterButtonMap->second->Render();
				this->RenderButtonImageColor(tButton,eGray100); //因为关闭按钮只有2个状态,额外增加此行增加鼠标移动到上面的状态反应
			}
		}
		if(m_bReceiveViewData && ModelViewRender)	ModelViewRender();
	}

}
//画一个框然后内部涂满颜色
void CNewUIWidgetTestSystem::RenderLineTable(int BarStartX,int BarStartY,int BarWidth,int BarHeight)
{
	EnableAlphaTest(1);
	//glColor4f(0.0, 0.0, 0.0, 1.0);
	glColor4f(0.0, 0.0, 0.0, 0.7);
	RenderColor(BarStartX, BarStartY, BarWidth, 1.0 );//上面边子1.0
	RenderColor(BarStartX, BarStartY, 1.0, BarHeight );//左边边子1.0
	RenderColor(BarStartX+BarWidth, BarStartY, 1.0, BarHeight );//右边边子1.0
	RenderColor(BarStartX, BarStartY+BarHeight, BarWidth, 1.0 );//下面边子1.0

	//glColor4f(0.0, 0.0, 0.0, 0.60000001);
	glColor4f(1.0, 1.0, 1.0, 0.30000001);
	RenderColor(BarStartX+1.0, BarStartY+1.0, BarWidth-1.0, BarHeight-1.0 );//中间涂满
	glEnable(GL_TEXTURE_2D);
	glColor4f(1.0, 1.0, 1.0, 1.0);
	EndRenderColor();
}
//用图片组成一个方框
void CNewUIWidgetTestSystem::RenderTable( int iPosX, int iPosY, int iWidth, int iHeight)
{
	//先填充一个半透明颜色
	EnableAlphaTest(1);
	glColor4f ( 0.f, 0.f, 0.f, 0.3f );							
	RenderColor( float(iPosX+3), float(iPosY+2), float(iWidth-7), float(iHeight-7));
	EndRenderColor();


	RenderImage(gstClientData.Image_Table_Top_Left, iPosX, iPosY, 14, 14);
	RenderImage(gstClientData.Image_Table_Top_Right, iPosX + iWidth - 14, iPosY, 14, 14);
	RenderImage(gstClientData.Image_Table_Bottom_Left, iPosX, iPosY + iHeight - 14, 14, 14);
	RenderImage(gstClientData.Image_Table_Bottom_Right, iPosX + iWidth - 14, iPosY + iHeight - 14, 14, 14);


	RenderImage(gstClientData.Image_Table_Top_Pixel, iPosX + 6, iPosY, iWidth - 12, 14);
	RenderImage(gstClientData.Image_Table_Right_Pixel, iPosX + iWidth - 14, iPosY + 6, 14, iHeight - 14);
	RenderImage(gstClientData.Image_Table_Bottom_Pixel, iPosX + 6, iPosY + iHeight - 14, iWidth - 12, 14);
	RenderImage(gstClientData.Image_Table_Left_Pixel, iPosX, iPosY + 6, 14, iHeight - 14);
}
//////////////////////////////////////////////////////////////////////////
void CNewUIWidgetTestSystem::MessageBox(MESSAGE_TYPE MessageType)
{
	unicode::t_string strMsgbox = GetStr(4);
	unicode::t_string strMsgbox2 = ""; 
	CustomSetCommonMessageBox(MessageType,strMsgbox,strMsgbox2,strMsgbox2,MSGBOX_FONT_NORMAL,eGold,
		&CNewUIWidgetTestSystem::MessageBoxOK,(void*)123,&CNewUIWidgetTestSystem::MessageBoxCancel,(void*)321);
}
//弹窗点击OK调用的函数,必须要static静态函数,同时只能一个参数,用于传递数据,修改后会导致错误
//pData可以是一个数值也可以是一个结构体也可以是一个类
void CNewUIWidgetTestSystem::MessageBoxOK(void * pData)
{
	//因为是静态函数,所以要调用类必须要加上g_pNewUIWidgetTestSystem
	//比如 g_pNewUIWidgetTestSystem->MessageBox();这样才行
	//printf("测试 返回OK 数据 %d",pData);

	CNewUIButton * pUIButton = g_pNewUIWidgetTestSystem->GetButtonObj(BUTTON_MESSAGEBOX1);
	if (pUIButton)
	{
		if (!pUIButton->IsLock())
		{
			pUIButton->Lock();//禁用并修改颜色
			pUIButton->ChangeTextColor(_ARGB(0XFF,150,150,150));
		}
	}
}
//弹窗点击Cancel调用的函数,必须要static静态函数,同时只能一个参数,用于传递数据,修改后会导致错误
//pData可以是一个数值也可以是一个结构体也可以是一个类
void CNewUIWidgetTestSystem::MessageBoxCancel(void * pData)
{
	//printf("测试 返回Cancel 数据 %d",pData);
	CNewUIButton * pUIButton = g_pNewUIWidgetTestSystem->GetButtonObj(BUTTON_MESSAGEBOX1);
	if (pUIButton)
	{
		if (pUIButton->IsLock())
		{
			pUIButton->UnLock();//取消禁用并修改颜色
			pUIButton->ChangeTextColor(_ARGB(255,255,255,255));
		}
	}
}
//////////////////////////////////////////////////////////////////////////
void CNewUIWidgetTestSystem::StrToHex(char * str,BYTE * btData)
{
	char tTemp[3]={0};
	for(int i=0;i<MAX_ITEMDBBYTE;i++)
	{
		memcpy(tTemp,&str[i*2],2);
		tTemp[2] = '\0';
		btData[i] = (BYTE)strtol(tTemp, NULL, 16);
		//printf("%02X\n",btData[i]);
	}
}
void CNewUIWidgetTestSystem::RunViewPort()
{
	m_stLogoData.bt_LogoRunSpeed++;
	if(m_stLogoData.bt_LogoRunSpeed >= m_stLogoData.bt_LogoSpeed)
	{
		m_stLogoData.bt_LogoRunSpeed = 0;
		m_stLogoData.bt_LogoRunCnt++;
	}
	//这个要放在这里
	if(m_stLogoData.bt_LogoRunCnt>=m_stLogoData.bt_LogoCnt)
	{
		m_stLogoData.bt_LogoRunCnt =0;
	}
}
void CNewUIWidgetTestSystem::LogoShowSingle(GameRankLogoData *stData,float PosX,float PosY,bool bMagnify )
{
	if (stData->iTexture == -1)
	{
		return;
	}
	BITMAP_t* pBitmap = GetBitmapTexture(stData->iTexture);

	float _BitmapWidth =  pBitmap->Width;
	float _BitmapHeight =  pBitmap->Height;

	float nTureSizeX = (float)stData->m_LogoSizeX;//60.0f;//大小
	float nTureSizeY = (float)stData->m_LogoSizeY;//20.0f;

	float XPos = (stData->bt_LogoRunCnt)%stData->bt_LogoRowCnt;//0-1 -
	float YPos = (stData->bt_LogoRunCnt)/stData->bt_LogoRowCnt;//0-1 -

	float mTureStartX = (XPos*nTureSizeX)/_BitmapWidth;//在大图片内存的位置1
	float mTureStartY = (YPos*nTureSizeY)/_BitmapHeight;////在大图片内存的位置2

	RenderBitmap(stData->iTexture, PosX, PosY, nTureSizeX, nTureSizeY, mTureStartX, mTureStartY, nTureSizeX/_BitmapWidth, nTureSizeY/_BitmapHeight,bMagnify,1,0.0f);//倒数2个参数	
}
void CNewUIWidgetTestSystem::GetData(int iType,BYTE *btData)
{
	char csTemp[60]={0};char csTemp2[60]={0};
	unicode::t_string strMsgbox = GetStr(61);
	if (iType == 0)
	{
		sprintf(csTemp2,strMsgbox.c_str(),0xC1,btData[0],btData[1],btData[2],btData[3]);
	}
	else if (iType == 1)
	{
		sprintf(csTemp2,strMsgbox.c_str(),0xC2,btData[0],btData[1],btData[2],btData[3]);
	}

	unicode::t_string strMsgbox2 = csTemp2; 
	unicode::t_string strMsgbox3 = ""; 
	CustomSetCommonMessageBox(MSGBOX_COMMON_TYPE_OK,strMsgbox2,strMsgbox3,strMsgbox3,MSGBOX_FONT_NORMAL,eGold);

}
void CNewUIWidgetTestSystem::GetViewInfoData(LPPMSG_VIEWCHARINFO_ANS ReceiveBuffer)
{
	if (ModelViewInit)
	{
		m_bReceiveViewData = true;
		memcpy(&m_ViewInfoData,ReceiveBuffer,sizeof(PMSG_VIEWCHARINFO_ANS));
		int iWidth = 174;//180
		int iHeight = 92;//141
		ModelViewInit(m_Pos.x+(190-iWidth)/2,m_Pos.y+60,iWidth, iHeight,m_ViewInfoData.btCharSet[0],&m_ViewInfoData.btCharSet[1],0.7,true,true);
		//获取身上装备

		//设置角色装备
		for(int i=0;i<MAX_EQUIPMENT;i++)
		{
			m_Equipment[i].Type = -1;
			m_Equipment[i].Number = 0;
			m_Equipment[i].Option1 = 0; //  眠啊 可记. ( 咀汲繁飘 )

			CItem_* pTargetItemSlot = &m_Equipment[i];
			CItem_* pTempItem = MngCreateItem2(&m_ViewInfoData.dbEqiment[i*PACKET_ITEM_LENGTH]);//这个是物品的封包数据,不是GM工具里面的二进制,长度也不一样	
			if(NULL == pTempItem)
			{
				continue;
			}
			pTempItem->lineal_pos = i;
			pTempItem->ex_src_type = 1;
			MngCopyItem(pTargetItemSlot,pTempItem);//复制数据
			MngDeleteItem(pTempItem);//删除临时数据
		}
		//装备的图片,以及模型的显示请自己处理,下面把装备栏的图片信息给与一定的参考
		/*
		IMAGE_INVENTORY_BACK_TOP = BITMAP_INTERFACE_NEW_PERSONALINVENTORY_BEGIN,	//"newui_item_back01.tga"
		IMAGE_INVENTORY_BACK_TOP2,	//"newui_item_back04.tga"
		IMAGE_INVENTORY_BACK_LEFT,	//"newui_item_back02-L.tga"
		IMAGE_INVENTORY_BACK_RIGHT,	//"newui_item_back02-R.tga"
		IMAGE_INVENTORY_BACK_BOTTOM,	//"newui_item_back03.tga"
		IMAGE_INVENTORY_ITEM_BOOT,	//"newui_item_boots.tga"
		IMAGE_INVENTORY_ITEM_HELM,	//"newui_item_cap.tga"
		IMAGE_INVENTORY_ITEM_FAIRY,	//"newui_item_fairy.tga"
		IMAGE_INVENTORY_ITEM_WING,	//"newui_item_wing.tga"
		IMAGE_INVENTORY_ITEM_RIGHT,	//"newui_item_weapon(L).tga"
		IMAGE_INVENTORY_ITEM_LEFT,	//"newui_item_weapon(R).tga"
		IMAGE_INVENTORY_ITEM_ARMOR,	//"newui_item_upper.tga"
		IMAGE_INVENTORY_ITEM_GLOVES,	//"newui_item_gloves.tga"
		IMAGE_INVENTORY_ITEM_PANTS,	//"newui_item_lower.tga"
		IMAGE_INVENTORY_ITEM_RING,	//"newui_item_ring.tga"
		IMAGE_INVENTORY_ITEM_NECKLACE,	//"newui_item_necklace.tga"
		IMAGE_INVENTORY_ITEM_RIDER = BITMAP_INVENTORY_ITEM_RIDER,
		IMAGE_INVENTORY_ITEM_EARRING = BITMAP_INVENTORY_ITEM_EARRING,
		IMAGE_INVENTORY_ITEM_HALO = BITMAP_INVENTORY_ITEM_HALO,

		MAIN_EQUIPMENG_Y_ADD = 83;

		m_EquipmentSlots[EQUIPMENT_HELPER].x = m_Pos.x+15;
		m_EquipmentSlots[EQUIPMENT_HELPER].y = m_Pos.y+44+MAIN_EQUIPMENG_Y_ADD;
		m_EquipmentSlots[EQUIPMENT_HELPER].width = 46;
		m_EquipmentSlots[EQUIPMENT_HELPER].height = 46;
		m_EquipmentSlots[EQUIPMENT_HELPER].dwBgImage = IMAGE_INVENTORY_ITEM_FAIRY;

		m_EquipmentSlots[EQUIPMENT_HELM].x = m_Pos.x+75;
		m_EquipmentSlots[EQUIPMENT_HELM].y = m_Pos.y+44+MAIN_EQUIPMENG_Y_ADD;
		m_EquipmentSlots[EQUIPMENT_HELM].width = 46;
		m_EquipmentSlots[EQUIPMENT_HELM].height = 46;
		m_EquipmentSlots[EQUIPMENT_HELM].dwBgImage = IMAGE_INVENTORY_ITEM_HELM;

		m_EquipmentSlots[EQUIPMENT_WING].x = m_Pos.x+120;
		m_EquipmentSlots[EQUIPMENT_WING].y = m_Pos.y+44+MAIN_EQUIPMENG_Y_ADD;
		m_EquipmentSlots[EQUIPMENT_WING].width = 61;
		m_EquipmentSlots[EQUIPMENT_WING].height = 46;
		m_EquipmentSlots[EQUIPMENT_WING].dwBgImage = IMAGE_INVENTORY_ITEM_WING;

		m_EquipmentSlots[EQUIPMENT_WEAPON_LEFT].x = m_Pos.x+135;
		m_EquipmentSlots[EQUIPMENT_WEAPON_LEFT].y = m_Pos.y+87+MAIN_EQUIPMENG_Y_ADD;
		m_EquipmentSlots[EQUIPMENT_WEAPON_LEFT].width = 46;
		m_EquipmentSlots[EQUIPMENT_WEAPON_LEFT].height = 66;
		m_EquipmentSlots[EQUIPMENT_WEAPON_LEFT].dwBgImage = IMAGE_INVENTORY_ITEM_LEFT;

		m_EquipmentSlots[EQUIPMENT_ARMOR].x = m_Pos.x+75;
		m_EquipmentSlots[EQUIPMENT_ARMOR].y = m_Pos.y+87+MAIN_EQUIPMENG_Y_ADD;
		m_EquipmentSlots[EQUIPMENT_ARMOR].width = 46;
		m_EquipmentSlots[EQUIPMENT_ARMOR].height = 66;
		m_EquipmentSlots[EQUIPMENT_ARMOR].dwBgImage = IMAGE_INVENTORY_ITEM_ARMOR;

		m_EquipmentSlots[EQUIPMENT_WEAPON_RIGHT].x = m_Pos.x+15;
		m_EquipmentSlots[EQUIPMENT_WEAPON_RIGHT].y = m_Pos.y+87+MAIN_EQUIPMENG_Y_ADD;
		m_EquipmentSlots[EQUIPMENT_WEAPON_RIGHT].width = 46;
		m_EquipmentSlots[EQUIPMENT_WEAPON_RIGHT].height = 66;
		m_EquipmentSlots[EQUIPMENT_WEAPON_RIGHT].dwBgImage = IMAGE_INVENTORY_ITEM_RIGHT;

		m_EquipmentSlots[EQUIPMENT_GLOVES].x = m_Pos.x+15;
		m_EquipmentSlots[EQUIPMENT_GLOVES].y = m_Pos.y+150+MAIN_EQUIPMENG_Y_ADD;
		m_EquipmentSlots[EQUIPMENT_GLOVES].width = 46;
		m_EquipmentSlots[EQUIPMENT_GLOVES].height = 46;
		m_EquipmentSlots[EQUIPMENT_GLOVES].dwBgImage = IMAGE_INVENTORY_ITEM_GLOVES;

		m_EquipmentSlots[EQUIPMENT_PANTS].x = m_Pos.x+75;
		m_EquipmentSlots[EQUIPMENT_PANTS].y = m_Pos.y+150+MAIN_EQUIPMENG_Y_ADD;
		m_EquipmentSlots[EQUIPMENT_PANTS].width = 46;
		m_EquipmentSlots[EQUIPMENT_PANTS].height = 46;
		m_EquipmentSlots[EQUIPMENT_PANTS].dwBgImage = IMAGE_INVENTORY_ITEM_PANTS;

		m_EquipmentSlots[EQUIPMENT_BOOTS].x = m_Pos.x+135;
		m_EquipmentSlots[EQUIPMENT_BOOTS].y = m_Pos.y+150+MAIN_EQUIPMENG_Y_ADD;
		m_EquipmentSlots[EQUIPMENT_BOOTS].width = 46;
		m_EquipmentSlots[EQUIPMENT_BOOTS].height = 46;
		m_EquipmentSlots[EQUIPMENT_BOOTS].dwBgImage = IMAGE_INVENTORY_ITEM_BOOT;

		m_EquipmentSlots[EQUIPMENT_RING_LEFT].x = m_Pos.x+114;
		m_EquipmentSlots[EQUIPMENT_RING_LEFT].y = m_Pos.y+150+MAIN_EQUIPMENG_Y_ADD;
		m_EquipmentSlots[EQUIPMENT_RING_LEFT].width = 28;
		m_EquipmentSlots[EQUIPMENT_RING_LEFT].height = 28;
		m_EquipmentSlots[EQUIPMENT_RING_LEFT].dwBgImage = IMAGE_INVENTORY_ITEM_RING;

		m_EquipmentSlots[EQUIPMENT_AMULET].x = m_Pos.x+54;
		m_EquipmentSlots[EQUIPMENT_AMULET].y = m_Pos.y+87+MAIN_EQUIPMENG_Y_ADD;
		m_EquipmentSlots[EQUIPMENT_AMULET].width = 28;
		m_EquipmentSlots[EQUIPMENT_AMULET].height = 28;
		m_EquipmentSlots[EQUIPMENT_AMULET].dwBgImage = IMAGE_INVENTORY_ITEM_NECKLACE;

		m_EquipmentSlots[EQUIPMENT_RING_RIGHT].x = m_Pos.x+54;
		m_EquipmentSlots[EQUIPMENT_RING_RIGHT].y = m_Pos.y+150+MAIN_EQUIPMENG_Y_ADD;
		m_EquipmentSlots[EQUIPMENT_RING_RIGHT].width = 28;
		m_EquipmentSlots[EQUIPMENT_RING_RIGHT].height = 28;
		m_EquipmentSlots[EQUIPMENT_RING_RIGHT].dwBgImage = IMAGE_INVENTORY_ITEM_RING;

		m_EquipmentSlots[EQUIPMENT_RIDER].x = m_Pos.x+54;
		m_EquipmentSlots[EQUIPMENT_RIDER].y = m_Pos.y+44+MAIN_EQUIPMENG_Y_ADD;
		m_EquipmentSlots[EQUIPMENT_RIDER].width = 28;
		m_EquipmentSlots[EQUIPMENT_RIDER].height = 28;
		m_EquipmentSlots[EQUIPMENT_RIDER].dwBgImage = IMAGE_INVENTORY_ITEM_RIDER;

		m_EquipmentSlots[EQUIPMENT_EARRING_RIGHT].x = m_Pos.x+54;
		m_EquipmentSlots[EQUIPMENT_EARRING_RIGHT].y = m_Pos.y+119+MAIN_EQUIPMENG_Y_ADD;
		m_EquipmentSlots[EQUIPMENT_EARRING_RIGHT].width = 28;
		m_EquipmentSlots[EQUIPMENT_EARRING_RIGHT].height = 28;
		m_EquipmentSlots[EQUIPMENT_EARRING_RIGHT].dwBgImage = IMAGE_INVENTORY_ITEM_EARRING;

		m_EquipmentSlots[EQUIPMENT_EARRING_LEFT].x = m_Pos.x+114;
		m_EquipmentSlots[EQUIPMENT_EARRING_LEFT].y = m_Pos.y+119+MAIN_EQUIPMENG_Y_ADD;
		m_EquipmentSlots[EQUIPMENT_EARRING_LEFT].width = 28;
		m_EquipmentSlots[EQUIPMENT_EARRING_LEFT].height = 28;
		m_EquipmentSlots[EQUIPMENT_EARRING_LEFT].dwBgImage = IMAGE_INVENTORY_ITEM_EARRING;

		m_EquipmentSlots[EQUIPMENT_HALO].x = m_Pos.x+114;
		m_EquipmentSlots[EQUIPMENT_HALO].y = m_Pos.y+87+MAIN_EQUIPMENG_Y_ADD;
		m_EquipmentSlots[EQUIPMENT_HALO].width = 28;
		m_EquipmentSlots[EQUIPMENT_HALO].height = 28;
		m_EquipmentSlots[EQUIPMENT_HALO].dwBgImage = IMAGE_INVENTORY_ITEM_HALO;

		*/
	}
	
}