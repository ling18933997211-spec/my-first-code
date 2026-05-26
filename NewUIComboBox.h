#pragma once

#include "NewUIBase.h"
#include "NewUISmallListBox.h"

// 仅供调用,实际代码实现在静态库UIControl.lib中

class CNewUIComboBox : public CNewUIObj
{
public:
	enum KEnumTypeCOMOBOBOXTYPE											// 
	{
		COMOBOOBX_TYPE_NOMARL,
		COMOBOOBX_TYPE_SMALL,
		COMOBOOBX_TYPE_VERY_SMALL,
	};
	enum KEnumTypeSIZE											// 
	{
		COMOBOBOX_SIZE1_WIDTH = 58,
		COMOBOBOX_SIZE1_HEIGHT = 15,
		COMOBOBOX_SIZE2_WIDTH = 43,
		COMOBOBOX_SIZE2_HEIGHT = 15,
		COMOBOBOX_SIZE3_WIDTH = 35,
		COMOBOBOX_SIZE3_HEIGHT = 15,
		COMOBOBOX_ARROW_WIDTH = 11,
		COMOBOBOX_ARROW_HEIGHT = 11,
	};

protected:
	BYTE						m_btType;
	int							m_iWidth;							//
	int							m_iHeight;							//
	int							m_iImage;
	POINT						m_ptPos;							//
	int							m_BtnMouseEvent;				// 
	stTextList					m_stTextList;
	DWORD						m_dwTextColor;

	CNewUISmallListBox			m_SmallListBox;
	int							IMAGE_COMOBOBOX_ARROW;
	int							IMAGE_COMOBOBOX_SIZE1;
	int							IMAGE_COMOBOBOX_SIZE2;
	int							IMAGE_COMOBOBOX_SIZE3;
public:
	CNewUIComboBox();
	virtual ~CNewUIComboBox();

	bool Create( int iX, int iY, int iType ,int iMaxRowCount,int dwTextColor,int dwListBackColor,int dwListSelectColor);//iType看KEnumTypeCOMOBOBOXTYPE里面的3个种类,大小不一样
	void SetSlectedText(const char* szSetText,int iValue);//指定选择某个选项
	void AddInitText( const char* szSetText,int iValue);
	void AddText( const char* szSetText,int iValue);
	void SetInit();
	void ClearText();

	stTextList *GetTextData();
	bool UpdateMouseInList();//检测鼠标是否在范围内
	void Release();

	float GetLayerDepth();

	void LoadImages();
	void UnloadImages();

	void SetPos(int x, int y);

	bool UpdateBtnEvent();
	bool UpdateMouseEvent();
	bool UpdateKeyEvent();
	bool Update();
	bool Render();
	void RenderList();

	int GetWidth() { return m_iWidth; }
	int GetHeight() { return m_iHeight; }

	void RenderText( const char* text, int x, int y, int sx, int sy, HFONT hFont, DWORD color, int sort );
};