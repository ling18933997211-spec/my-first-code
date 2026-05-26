#pragma once

#include "UIDefine.h"
#include "NewUIButton.h"

class CCheckBox : public CNewUIBaseButton
{

	HFONT	m_hTextFont;		// 텍스트 폰트
	int		m_CurImgIndex;		// 체크 박스 이미지 인덱스 
	WORD	m_ImgWidth;			// 이미지 넓이
	WORD	m_ImgHeight;		// 이미지 높이


	POINT	m_Pos;				// 위치
	POINT	m_Size;				// 크기
		
	unicode::t_string m_StrCheckBoxText;	// 체크박스 설명 텍스트,	'ㅁ 체크박스 설명'
	bool	m_BSelected;		// 체크 박스가 선택되어졌는가
	DWORD	m_dwColor;

	void Initialize();
	void Destroy();

public:
	CCheckBox();
	virtual ~CCheckBox();

	bool Create(int iImgindex, int iX, int iY, int iSizeX, int iSizeY, const unicode::t_string &strCheckBoxText);

	void SetPos( const POINT& pos ) {m_Pos = pos;};
	void SetSize( const POINT& size ) {m_Size = size;};
	void SetPos( int x, int y ) {m_Pos.x = x; m_Pos.y = y; };
	void SetSize( int sx, int sy ) {m_Size.x = sx; m_Size.y = sy; };

	bool IsSelected(){ return m_BSelected;};
	void SetSelected(bool bSelected) { m_BSelected = bSelected; };

	const POINT& GetPos() { return m_Pos; };
	const POINT& GetSize() { return m_Size; };
		
	void RegisterImgIndex( int imgindex);
	void ChangeCheckBoxInfo( int x, int y, int sx, int sy );
	void ChangeCheckBoxImgState( int imgindex);
	void ChangeCheckBoxText(const unicode::t_string &checkBoxText);

	bool UpdateMouseEvent();
	bool Render();

	//菱성속돨
	void RenderText( const char* text, int x, int y, int sx, int sy, HFONT hFont, DWORD color, int sort );
	void SetColor( DWORD dwColor ) {this->m_dwColor = dwColor; };
	DWORD GetColor(){return this->m_dwColor;};
	void SetFont( HFONT hfFount ) {this->m_hTextFont = hfFount; };
	HFONT GetFont(){return this->m_hTextFont;};
};


