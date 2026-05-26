#pragma once

#include "NewUIBase.h"
#include "NewUISmallScrollBar.h"

// 仅供调用,实际代码实现在静态库UIControl.lib中

struct stTextList
{
	string			strName;
	POINT			ptPos;
	int				iValue;
	bool			bSelected;

	void Clear()
	{
		this->strName.clear();
		this->bSelected = false;
		this->iValue = 0;
	};
};
typedef std::vector<stTextList*>			TextVt; 

class CNewUISmallListBox : public CNewUIObj
{
public:
	enum KEnumType										
	{
		TEXT_DISTANCE_PER_LINE = 13,
	};

	struct stRGB_f 
	{
		float r;
		float g;
		float b;
		float a;
	};

protected:
	int							m_iWidth;							// 胶农费官狼 こ欣
	int							m_iHeight;							// 胶农费官狼 臭捞
	int							m_iMaxRowCount;
	POINT						m_ptPos;			
	POINT						m_ptSize;// 胶农费官狼 困摹
	int							m_BtnMouseEvent;				// 胶农费 滚瓢 付快胶 努腐 捞亥飘
	BYTE						m_btTextPerLine;
	BYTE						m_btTextPerLineAdd;
	TextVt						m_vtText;
	stTextList*					m_pSelectedTextList;
	CNewUISmallScrollBar		m_ScrollBar;
	DWORD						m_dwTextColor;
	DWORD						m_dwBackColor;
	DWORD						m_dwSelectColor;					
	stRGB_f						m_stBackColor;						
	stRGB_f						m_stSelectColor;					//选中颜色如果改为Color4f(0,0,0,0),那么就是直接显示,不显示选中颜色了
	bool						m_bClickClose;						//选中或者点击空白后关闭
	bool						m_bSelectedTextBlod;				//选中的加粗
	bool						m_bShowSelectedBackColor;			//设置开启后那么选择的文字底部显示颜色,同时鼠标路过其他文字的时候不再显示底部颜色
	bool						m_bShowMaxRowLineTable;				//设置开启后直接按照最大数量去显示背景边框
public:
	CNewUISmallListBox();
	virtual ~CNewUISmallListBox();

	bool Create( int iX, int iY, int iSX, int iSY,int iMaxRowCount,int dwTextColor,int dwBackColor,int dwSelectColor);					
	void Release();
	void SetInit();

	float GetLayerDepth();

	void LoadImages();
	void UnloadImages();

	stTextList * GetSelectData(){return m_pSelectedTextList;}
	void SetSlectedText(const char* szSetText,int iValue);
	void SetPos(int x, int y);
	void ClearText();
	bool AddText( const char* szSetText,int iValue);
	int TextCount();
	void SetScrollBarPercentInit(){this->m_ScrollBar.SetPercent(0.0f);};
	void SetClickClose(bool bUse){m_bClickClose = bUse;};
	void SetSelectedTextBlod(bool bUse){m_bSelectedTextBlod = bUse;};
	void SetSelectedBackColor(bool bUse){m_bShowSelectedBackColor = bUse;};
	void SetShowMaxRowLineTable(bool bUse){m_bShowMaxRowLineTable = bUse;};

	void RenderColorSelect(int iX, int iY, int iSX, int iSY);

	bool UpdateMouseIn();//检测鼠标是否在范围内
	bool UpdateBtnEvent();
	bool UpdateMouseEvent();
	bool UpdateKeyEvent();
	bool Update();
	bool Render();
	void RenderLineTable();

	int GetWidth() { return m_iWidth; }
	int GetHeight() { return m_iHeight; }

	void RenderText( const char* text, int x, int y, int sx, int sy, HFONT hFont, DWORD color, int sort );
};