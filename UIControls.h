#pragma once

// 仅供调用,实际代码实现在静态库UIControl.lib中

using namespace std;

#include "UIDefine.h"
//////////////////////////////////////////////////////////////////////////
enum UISTATES
{
	UISTATE_NORMAL = 0, UISTATE_RESIZE, UISTATE_SCROLL, UISTATE_HIDE,
	UISTATE_MOVE, UISTATE_READY, UISTATE_DISABLE
};

enum UIOPTIONS
{
	UIOPTION_NULL = 0,				//
	UIOPTION_NUMBERONLY = 1,		// 
	UIOPTION_SERIALNUMBER = 2,		// 
	UIOPTION_ENTERIMECHKOFF = 4,	// 
	UIOPTION_PAINTBACK = 8			// 
};

enum UI_MESSAGE_ENUM
{							// Func						|Param1				|Param2
	UI_MESSAGE_NULL = 0,	// NULL


	UI_MESSAGE_SELECT,		// 
	UI_MESSAGE_HIDE,		// 
	UI_MESSAGE_MAXIMIZE,	// 
	UI_MESSAGE_CLOSE,		// 
	UI_MESSAGE_BOTTOM,		// 


	UI_MESSAGE_SELECTED,	// 
	UI_MESSAGE_TEXTINPUT,	// 
	UI_MESSAGE_P_MOVE,		// 
	UI_MESSAGE_P_RESIZE,	// 
	UI_MESSAGE_BTNLCLICK,	// 
	UI_MESSAGE_TXTRETURN,	// 
	//												 
	UI_MESSAGE_YNRETURN,	// 


	UI_MESSAGE_LISTDBLCLICK,// 
	UI_MESSAGE_LISTSCRLTOP,	// 
	UI_MESSAGE_LISTSELUP,	// 
	UI_MESSAGE_LISTSELDOWN	// 
};

struct UI_MESSAGE
{
	int m_iMessage;
	int m_iParam1;
	int m_iParam2;
};
////////////////////////////////////////////////////////////////////////////////////////////////////

class CUIMessage
{
public:
	CUIMessage() {}
	virtual ~CUIMessage() { m_MessageList.clear(); }

	void SendUIMessage(int iMessage, int iParam1, int iParam2);
	void GetUIMessage();
protected:
	deque<UI_MESSAGE> m_MessageList;
	UI_MESSAGE m_WorkMessage;			
};
////////////////////////////////////////////////////////////////////////////////////////////////////
class CUIControl : public CUIMessage
{
public:
	CUIControl();
	virtual ~CUIControl() {}

	DWORD GetUIID() { return m_dwUIID; }
	void SetParentUIID(DWORD dwParentUIID) { m_dwParentUIID = dwParentUIID; }
	DWORD GetParentUIID() { return m_dwParentUIID; }
	virtual void SetState(int iState);
	int GetState();
	void SetOption(int iOption) { m_iOptions = iOption; }
	BOOL CheckOption(int iOption) { return m_iOptions & iOption; }

	void SendUIMessageDirect(int iMessage, int iParam1, int iParam2);

	void SetPosition(int iPos_x, int iPos_y);
	int GetPosition_x() { return m_iPos_x; }
	int GetPosition_y() { return m_iPos_y; }
	virtual void SetSize(int iWidth, int iHeight);
	int GetWidth() { return m_iWidth; }
	int GetHeight() { return m_iHeight; }
	virtual void SetArrangeType(int iArrangeType = 0, int iRelativePos_x = 0, int iRelativePos_y = 0);
	virtual void SetResizeType(int iResizeType = 0, int iRelativeWidth = 0, int iRelativeHeight = 0);
	virtual void Render() {}
	virtual BOOL DoAction(BOOL bMessageOnly = FALSE);

protected:
	virtual void DoActionSub(BOOL bMessageOnly) {	if(bMessageOnly == TRUE)	return;		}
	virtual BOOL DoMouseAction() { return TRUE; }
	virtual void DefaultHandleMessage();			
	virtual BOOL HandleMessage() { return FALSE; }	

protected:
	DWORD m_dwUIID;		
	DWORD m_dwParentUIID;	
	int m_iState;
	int m_iOptions;
	int m_iPos_x, m_iPos_y;
	int m_iWidth, m_iHeight;
	int m_iArrangeType;		
	int m_iResizeType;		
	int m_iRelativePos_x, m_iRelativePos_y;
	int m_iRelativeWidth, m_iRelativeHeight;
	int m_iCoordType;		
};
////////////////////////////////////////////////////////////////////////////////////////////////////
class CUITextInputBox : public CUIControl
{
public:
	CUITextInputBox();
	virtual ~CUITextInputBox();

	virtual void SetSize(int iWidth, int iHeight);

	virtual void Init(HWND hWnd, int iWidth, int iHeight, int iMaxLength = 50, BOOL bIsPassword = FALSE);
	virtual void Render();
	virtual void GiveFocus(BOOL bSel = FALSE);	

	virtual void SetState(int iState);	
	virtual void SetFont(HFONT hFont);	
	virtual void SetMultiline(BOOL bUseFlag) { m_bUseMultiLine = bUseFlag; }	

	virtual void SetTextLimit(int iLimit);	
	virtual void SetTextColor(BYTE a, BYTE r, BYTE g, BYTE b) { m_dwTextColor = _ARGB(a, r, g, b); }
	virtual void SetBackColor(BYTE a, BYTE r, BYTE g, BYTE b) { m_dwBackColor = _ARGB(a, r, g, b); }
	virtual void SetSelectBackColor(BYTE a, BYTE r, BYTE g, BYTE b) { m_dwSelectBackColor = _ARGB(a, r, g, b); }
	virtual void SetText(const char* pszText);	
	virtual void GetText(char* pszText, int iGetLenght = MAX_TEXT_LENGTH);	

	HWND GetHandle() { return m_hEditWnd; }
	HWND GetParentHandle() { return m_hParentWnd; }
	BOOL HaveFocus() { return (GetHandle() == GetFocus()); }	
	BOOL UseMultiline() { return m_bUseMultiLine; }
	virtual void SetTabTarget(CUITextInputBox * pTabTarget) {  m_pTabTarget = pTabTarget; }
	CUITextInputBox * GetTabTarget() { return m_pTabTarget; }

	virtual void Lock(BOOL bFlag) { m_bLock = bFlag; }
	virtual BOOL IsLocked() { return m_bLock; }
	BOOL IsPassword() { return m_bPasswordInput; }

	virtual void SetIMEPosition();
	bool GetUseScrollbar() { return m_bUseScrollbarRender; }		
	void SetUseScrollbar(bool _scrollbar = TRUE) { m_bUseScrollbarRender = _scrollbar; }

protected:
	virtual BOOL DoMouseAction();
	void RenderScrollbar();

	void WriteText(int iOffset, int iWidth, int iHeight);
	void UploadText(int sx,int sy,int Width,int Height);

public:
	WNDPROC m_hOldProc;
	int m_iCaretBlinkTemp;		

protected:
	HWND m_hParentWnd;
	HWND m_hEditWnd;
	HDC m_hMemDC;
	HBITMAP m_hBitmap;
	BYTE* m_pFontBuffer;			

	CUITextInputBox* m_pTabTarget;	

	DWORD m_dwTextColor;
	DWORD m_dwBackColor;
	DWORD m_dwSelectBackColor;

	float m_fCaretWidth;
	float m_fCaretHeight;

	BOOL m_bPasswordInput;
	BOOL m_bLock;

	BOOL m_bIsReady;
	int m_iRealWindowPos_x;
	int m_iRealWindowPos_y;

	BOOL m_bUseMultiLine;	
	BOOL m_bScrollBtnClick;
	BOOL m_bScrollBarClick;
	int m_iNumLines;		
	float m_fScrollBarWidth;
	float m_fScrollBarRange_top;
	float m_fScrollBarRange_bottom;
	float m_fScrollBarHeight;
	float m_fScrollBarPos_y;
	float m_fScrollBarClickPos_y;
	bool m_bUseScrollbarRender;
};
////////////////////////////////////////////////////////////////////////////////////////////////////