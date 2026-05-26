#pragma once

#include "UIDefine.h"

// 仅供调用,实际代码实现在静态库UIControl.lib中

class CUIRenderText
{
	CUIRenderText();

public:
	virtual ~CUIRenderText();

	static HDC	GetFontDC() ;
	static BYTE* GetFontBuffer() ;
	static DWORD GetTextColor() ;
	static DWORD GetBgColor() ;
	static void SetTextColor(BYTE byRed, BYTE byGreen, BYTE byBlue, BYTE byAlpha);
	static void SetTextColor(DWORD dwColor);
	static void SetBgColor(BYTE byRed, BYTE byGreen, BYTE byBlue, BYTE byAlpha);
	static void SetBgColor(DWORD dwColor);
	static void SetFont(HFONT hFont);
	static void RenderText(int iPos_x, int iPos_y, const char* pszText, int iBoxWidth = 0, int iBoxHeight = 0, int iSort = RT3_SORT_LEFT, OUT SIZE* lpTextSize = NULL);
	static void RenderText( const char* text, int x, int y, int sx, int sy, HFONT hFont, DWORD color, DWORD backcolor, int sort );
};