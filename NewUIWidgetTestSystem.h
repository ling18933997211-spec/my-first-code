#include "NewUIBase.h"
#include "NewUIManager.h"
#include "NewUI3DRenderMng.h"
#include "NewUIControlBase.h"

class CNewUIWidgetTestSystem  : public CNewUIObj  , public CNewUIControl  , public INewUI3DRenderObj
{
public:
	enum
	{
		TEXT_COUNT	= 70,//文字的数量
	};
	enum FRAME_SZIE
	{
		MAIN_WIDTH = 190,
		MAIN_HEIGHT = 350,//227,
	};
	enum
	{
		ITEM_SIZE	= 40,
		ITEM_BOX_X	= 35,
		ITEM_BOX_Y	= 60,

		ITEM_BOX2_X	= 115,
		ITEM_BOX2_Y	= 60,

		LOGO_TABLE_X = 10,
		LOGO_TABLE_Y = 150,
		LOGO_TABLE_WIDTH	= 170,
		LOGO_TABLE_HEIGHT	= 100,
	};
	enum IMAGE_SIZE		//空间的大小
	{
		//框架大小
		FRAME_UP_WIDTH						= 190,//上面
		FRAME_UP_HEIGHT						= 64,
		FRAME_MIDDLE_WIDTH					= 21,//中间
		FRAME_MIDDLE_HEIGHT					= 10,
		FRAME_DOWN_WIDTH					= 190,//下面
		FRAME_DOWN_HEIGHT					= 45,
		//分割线的大小
		LINE_TYPE_1_WIDTH					= 154,
		LINE_TYPE_1_HEIGHT					= 2,
		LINE_TYPE_2_WIDTH					= 188,
		LINE_TYPE_2_HEIGHT					= 21,
		//按钮的大小
		BUTTON_EMPTY_WIDTH					= 108,
		BUTTON_EMPTY_HEIGHT					= 29,
		BUTTON_SMALL_EMPTY_WIDTH			= 64,
		BUTTON_SMALL_EMPTY_HEIGHT			= 29,
		BUTTON_VERYSMALL_EMPTY_WIDTH		= 53,
		BUTTON_VERYSMALL_EMPTY_HEIGHT		= 23,
		BUTTON_VERY_VERYSMALL_EMPTY_WIDTH	= 36,
		BUTTON_VERY_VERYSMALL_EMPTY_HEIGHT	= 23,
		//左右箭头大小
		ARROW_WIDTH							= 17,
		ARROW_HEIGHT						= 18,
		//TAB切换
		BUTTON_TAB_TYPE1_WIDTH				= 56,
		BUTTON_TAB_TYPE1_HEIGHT				= 22,
		BUTTON_TAB_TYPE2_WIDTH				= 33,
		BUTTON_TAB_TYPE2_HEIGHT				= 22,
		//输入框背景
		BUTTON_TEXT_INPUT_TYPE1_WIDTH		= 56,
		BUTTON_TEXT_INPUT_TYPE1_HEIGHT		= 15,
		BUTTON_TEXT_INPUT_TYPE2_WIDTH		= 43,
		BUTTON_TEXT_INPUT_TYPE2_HEIGHT		= 15,
		BUTTON_TEXT_INPUT_TYPE3_WIDTH		= 56,
		BUTTON_TEXT_INPUT_TYPE3_HEIGHT		= 35,
		//单选按钮
		BUTTON_OPTION_WIDTH					= 15,
		BUTTON_OPTION_HEIGHT				= 15,
		//选择按钮
		BUTTON_CHECKBOX_WIDTH				= 15,
		BUTTON_CHECKBOX_HEIGHT				= 15,
	};
	enum TAB_BUTTON_INDEX
	{
		TAB_TYPE1 = 0,	// 
		TAB_TYPE2,		//
		TAB_TYPE3,		//
		TAB_TYPE4,
	};
	enum BUTTON_INDEX
	{
		BUTTON_EXIT,//离开
		BUTTON_MESSAGEBOX1,//弹窗测试1
		BUTTON_MESSAGEBOX2,//弹窗测试2
		BUTTON_MESSAGEBOX3,//弹窗测试3

		BUTTON_JOB_0,//职业0专用按钮
		BUTTON_JOB_1,//职业1专用按钮
		BUTTON_JOB_2,//职业2专用按钮
		BUTTON_JOB_3,//职业3专用按钮
		BUTTON_JOB_4,//职业4专用按钮
		BUTTON_JOB_5,//职业5专用按钮
		BUTTON_JOB_6,//职业6专用按钮

		BUTTON_CHECKBOX_TEST,//按钮和选择框测试使用
		BUTTON_SOCKET_TEST,//通讯测试按钮
	};
	//文本输入框
	enum TEXT_INPUT_INDEX
	{
		TEXT_INPUT_VALUE,
		TEXT_INPUT_VALUE2,
	};
	//单选框
	enum OPTION_BUTTON_INDEX
	{
		OPTION_BUTTON_TEST,
	};
	enum CHECK_BOX_INDEX
	{
		CHECK_BOX_TYPE2_BEGIN = 0,
		CHECK_BOX_BUTTON_TEST1 = CHECK_BOX_TYPE2_BEGIN,		//
		CHECK_BOX_BUTTON_TEST2 ,		
		CHECK_BOX_BUTTON_TEST3 ,
		CHECK_BOX_BUTTON_TEST4 ,
		CHECK_BOX_TYPE2_END = CHECK_BOX_BUTTON_TEST4,
	};
	//下拉列表框
	enum COMBO_BOX_INDEX
	{
		COMOBO_BOX_TEST = 0,
	};
public:
	CNewUIWidgetTestSystem();
	virtual~CNewUIWidgetTestSystem();

	bool Create(CNewUIManager* pNewUIMng,CNewUI3DRenderMng* pNewUI3DRenderMng, void *pData,bool bUse3D);
	void Release();

	void SetSize();
	void ChangeSize();
	void SetPos(int x, int y);
	void ChangePos(int x, int y);
	BOOL InRect(int x,int y);

	bool UpdateMouseEvent();
	bool UpdateKeyEvent();
	bool Update();
	bool Render();

	float GetLayerDepth();//设置UI层次优先级	
	void OpeningProcess();
	void ClosingProcess();
	void SetClass(int iClass){m_iMyClass = iClass;};//CNewUIControl的纯虚函数
	//
	bool IsVisible() const	{return CNewUIObj::IsVisible(); }
	void Render3D();
	static void UI2DEffectCallback(LPVOID pClass, DWORD dwParamA, DWORD dwParamB);
	void RenderNumberOfItem();
	void RenderToolTips();
	//
public:
	void MessageBox(MESSAGE_TYPE MessageType);
	static void MessageBoxOK(void * pData);//弹窗点击OK调用的函数,必须要static静态函数,同时只能一个参数,用于传递数据,修改后会导致错误
	static void MessageBoxCancel(void * pData);//弹窗点击Cancel调用的函数,必须要static静态函数,同时只能一个参数,用于传递数据,修改后会导致错误
protected:
	void LoadImages();
	void UnloadImages();
	void InitWidgets();
	void InitStr();//控件中用的文字
	const char* GetStr(int iIndex){if (iIndex>=0 && iIndex <TEXT_COUNT) {return m_strText[iIndex].c_str();}return NULL;};
	void UpdateWidgets();
	void RenderFrame();
	void RenderContents();
	void RenderWidgets();
	void RenderLineTable(int BarStartX,int BarStartY,int BarWidth,int BarHeight);
	void RenderTable( int iPosX, int iPosY, int iWidth, int iHeight);
public:
	void StrToHex(char * str,BYTE * btData);
	void RunViewPort();
	void LogoShowSingle(GameRankLogoData *stData,float PosX,float PosY,bool bMagnify );
	void GetData(int iType,BYTE *btData);
	void GetViewInfoData(LPPMSG_VIEWCHARINFO_ANS ReceiveBuffer);
private:
	CNewUIManager*			m_pNewUIMng;
	CNewUI3DRenderMng*		m_pNewUI3DRenderMng;
	void*					m_pData;
	POINT					m_Pos;
	POINT					m_OldPos;
	bool					m_bUse3D;
	//
	float					m_fHeight;//实际的高度,使用变量可以单独控制高度,不想控制那么直接设置为固定数值就行了
	//
	string					m_strText[TEXT_COUNT];//各种文字
	//
	CNewUISmallListBox		m_SmallListBox;
	//
	CItem_					m_ShowItem;
	CItem_	*				m_pShowItem2;//这个是通过GM工具的Hex:数值来获取的物品数据
	//
	GameRankLogoData		m_stLogoData;
	//
	CItem_					m_Equipment[MAX_EQUIPMENT];
	//
	PMSG_VIEWCHARINFO_ANS	m_ViewInfoData;
	bool					m_bReceiveViewData;
};
extern CNewUIWidgetTestSystem *g_pNewUIWidgetTestSystem;