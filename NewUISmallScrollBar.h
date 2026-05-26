#pragma once

#include "NewUIBase.h"
#include "NewUIManager.h"
#include "UIDefine.h"
#include "NewUIButton.h"

// 仅供调用,实际代码实现在静态库UIControl.lib中
class CNewUISmallScrollBar : public CNewUIObj
{
	//===================================================================
	// ENUM IMAGE_LIST TYPE
	//===================================================================
	enum KEnumTypeSCROLLBTN											
	{
		SCROLLBTN_WIDTH = 10,
		SCROLLBTN_HEIGHT = 20,
		SCROLLBAR_TOP_WIDTH = 6,
		SCROLLBAR_TOP_HEIGHT = 3,
		SCROLLBAR_MIDDLE_WIDTH = 6,
		SCROLLBAR_MIDDLE_HEIGHT = 10
	};

	enum KEnumTypeSCROLLBAR_MOUSEBTN								
	{
		SCROLLBAR_MOUSEBTN_INVALID	 = -1,
		SCROLLBAR_MOUSEBTN_FIRST,
		SCROLLBAR_MOUSEBTN_NORMAL = SCROLLBAR_MOUSEBTN_FIRST,		
		SCROLLBAR_MOUSEBTN_OVER,									
		SCROLLBAR_MOUSEBTN_CLICKED,									
		SCROLLBAR_MOUSEBTN_TOTAL,						
		SCROLLBAR_MOUSEBTN_LAST		= SCROLLBAR_MOUSEBTN_TOTAL - 1,
	};

protected:
	int							m_iWidth;							
	int							m_iHeight;							
	POINT						m_ptPos;							
		
	POINT						m_ptScrollBtnStartPos;				
	POINT						m_ptScrollBtnPos;					
		
	int							m_iScrollBarPickGap;				
		
	int							m_iScrollBarMovePixel;				
	int							m_iScrollBarHeightPixel;			
	int							m_iScrollBarMiddleNum;				
	int							m_iScrollBarMiddleRemainderPixel;	
		
	int							m_iScrollBtnMouseEvent;				
	bool						m_bScrollBtnActive;					
		
	float						m_fPercentOfSize;					
		
	int							m_iBeginPos;						
	int							m_iCurPos;							
	int							m_iMaxPos;							

	bool						m_bLoadImage;						//是否载入图片

	int							IMAGE_SCROLL_TOP;				
	int							IMAGE_SCROLL_MIDDLE;													
	int							IMAGE_SCROLL_BOTTOM;												
	int							IMAGE_SCROLLBAR_ON;												
	int							IMAGE_SCROLLBAR_OFF;
public:
	CNewUISmallScrollBar();
	virtual ~CNewUISmallScrollBar();
		
	bool Create( int iX, int iY, int iHeight );					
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
		
	void UpdateScrolling();
	void ScrollUp( int iMoveValue );
	void ScrollDown( int iMoveValue );
		
	float GetPercent() { return m_fPercentOfSize; }
	void SetPercent( float fPercent );
		
	int GetMaxPos() { return m_iMaxPos; }
	void SetMaxPos( int iMaxPos );
		
	int GetCurPos() { return m_iCurPos; }
	void SetCurPos( int iMoveValue );

	int GetWidth() { return m_iWidth; }
	int GetHeight() { return m_iHeight; }
};