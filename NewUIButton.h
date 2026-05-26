
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "UIDefine.h"

// 仅供调用,实际代码实现在静态库UIControl.lib中

enum BUTTON_STATE	
{
	BUTTON_STATE_UP = 0,
	BUTTON_STATE_DOWN,
	BUTTON_STATE_OVER,
	BUTTON_STATE_LOCK,
};

enum RADIOGROUPEVENT
{
	RADIOGROUPEVENT_NONE = -1,
};

struct ButtonInfo 
{
	int s_ImgIndex;
	int s_BTstate;
	unsigned int s_imgColor;
	unsigned int s_FontColor;

		
	ButtonInfo() : s_ImgIndex(0), s_BTstate(0), s_imgColor(0xffffffff) { }
};
	
typedef map<int, ButtonInfo>  ButtonStateMap;
	
class CNewUIBaseButton  
{
public:
	CNewUIBaseButton();
	virtual ~CNewUIBaseButton();

public:
	void SetPos( const POINT& pos );
	void SetSize( const POINT& size );
	void SetPos( int x, int y );
	void SetSize( int sx, int sy );
		
public:
	const POINT& GetPos();
	const POINT& GetSize();
	const BUTTON_STATE GetBTState();

public:
	virtual void Lock();
	virtual void UnLock();
	bool IsLock();

public:
	bool RadioProcess();
	bool Process();

protected:
	POINT					m_Pos;
	POINT					m_Size;
	BUTTON_STATE			m_EventState;
	bool					m_Lock;	
};

inline
void CNewUIBaseButton::SetPos( const POINT& pos )
{
	m_Pos = pos;
}

inline
void CNewUIBaseButton::SetSize( const POINT& size )
{
	m_Size = size;
}

inline
const POINT& CNewUIBaseButton::GetPos()
{
	return m_Pos;
}

inline
const POINT& CNewUIBaseButton::GetSize()
{
	return m_Size;
}

inline
const BUTTON_STATE CNewUIBaseButton::GetBTState()
{
	return m_EventState;
}

inline
bool CNewUIBaseButton::IsLock()
{
	return m_Lock;
}

class CNewUIButton : public CNewUIBaseButton
{
public:
	CNewUIButton();
	virtual ~CNewUIButton();
	void ChangeButtonImgState( bool imgregister, int imgindex, 
								bool overflg = false, bool bLockImage = false, bool bClickEffect = false );

	void ChangeButtonInfo( int x, int y, int sx, int sy );

private:
	void Initialize();
	void Destroy();
		
public:
	void RegisterButtonState( BUTTON_STATE eventstate, int imgindex, int btstate );
	void UnRegisterButtonState();

public:
	void ChangeImgColor( BUTTON_STATE eventstate, unsigned int color );
	void ChangeText( unicode::t_string btname );
	void SetFont( HFONT hFont );				

	void ChangeButtonState( BUTTON_STATE eventstate, int iButtonState );
	void MoveTextPos(int iX, int iY);		

	void ChangeButtonStateWithColor( BUTTON_STATE eventstate, int iButtonState ,DWORD dwColor); //新增
	int	GetButtonEventStateImageIndex( BUTTON_STATE eventstate);//新增

	void ChangeTextBackColor( const DWORD bcolor );
	void ChangeTextColor( const DWORD color );

	void ChangeToolTipText( unicode::t_string tooltiptext, bool istoppos = false );
	void ChangeToolTipTextColor( const DWORD color );
	void SetToolTipFont( HFONT hFont );
	POINT GetToolTipRelativePos();  
	void SetToolTipRelativePos( int iX, int iY ); 

	void ChangeImgIndex( int imgindex, int curimgstate = 0 );
	void ChangeAlpha( unsigned char fAlpha, bool isfontalph = true ); // 0 ~ 255
	void ChangeAlpha( float fAlpha, bool isfontalph = true ); // 0.0f ~ 1.0f

	void Lock();
	void UnLock();
		
public:
	bool UpdateMouseEvent();

public:
		
	bool Render( bool RendOption = false );

private:
	void ChangeFrame();

private:
	ButtonStateMap           m_ButtonInfo;

private:
	unicode::t_string		m_Name;
	unicode::t_string		m_TooltipText;

	HFONT					m_hTextFont;			
	HFONT					m_hToolTipFont;			
	DWORD					m_NameColor;
	DWORD					m_NameBackColor;
	DWORD					m_TooltipTextColor;

	int						m_CurImgIndex;
	int						m_CurImgState;

	WORD					m_ImgWidth;
	WORD					m_ImgHeight;

	unsigned int			m_CurImgColor;
	bool					m_IsTopPos;
	bool                    m_IsImgWidth;
		
	unsigned char			m_fAlpha;

	bool					m_bClickEffect;				
	int						m_iMoveTextPosX;
	int						m_iMoveTextPosY;
	POINT					m_ptToolTipRelativePos;		
};

inline
void CNewUIButton::ChangeText( unicode::t_string btname )
{
	m_Name = btname;
}

inline
void CNewUIButton::SetFont( HFONT hFont )
{
	m_hTextFont = hFont;	
}

inline
void CNewUIButton::ChangeTextBackColor( const DWORD bcolor )
{
	m_NameBackColor = bcolor;
}
	
inline
void CNewUIButton::ChangeTextColor( const DWORD color )
{
	m_NameColor = color;
}

inline
void CNewUIButton::ChangeToolTipText( unicode::t_string tooltiptext, bool istoppos )
{
	m_TooltipText = tooltiptext; 
	m_IsTopPos = istoppos;
	//m_hToolTipFont = g_hFont;
}

inline
	void CNewUIButton::SetToolTipFont( HFONT hFont )	
{
	m_hToolTipFont = hFont;
}

inline
void CNewUIButton::ChangeToolTipTextColor( const DWORD color )
{
	m_TooltipTextColor = color;
}
	
inline
POINT CNewUIButton::GetToolTipRelativePos()
{
	return m_ptToolTipRelativePos;
}
inline
void CNewUIButton::SetToolTipRelativePos( int iX, int iY )
{
	m_ptToolTipRelativePos.x = iX;
	m_ptToolTipRelativePos.y = iY;
}

class CNewUIRadioButton : public CNewUIBaseButton
{
public:
	CNewUIRadioButton();
	virtual ~CNewUIRadioButton ();

public:
	void ChangeRadioButtonImgState(int imgindex, bool bMouseOnImage, bool bLockImage, bool bClickEffect);
	void ChangeRadioButtonInfo(int x, int y, int sx, int sy);
	void ChangeFrame( BUTTON_STATE eventstate );

public:
	void ChangeImgColor( BUTTON_STATE eventstate, unsigned int color );
	void ChangeText(unicode::t_string btname);
	void ChangeTextBackColor(const DWORD bcolor);
	void ChangeTextColor(const DWORD color);
	void ChangeButtonState( BUTTON_STATE eventstate, int iButtonState );
	void ChangeButtonState( int iImgIndex, BUTTON_STATE eventstate, int iButtonState );
	void SetFont(HFONT hFont);
	void Lock();
	void UnLock();

public:
	void RegisterButtonState(BUTTON_STATE eventstate, int imgindex, int btstate);
	void UnRegisterButtonState();

public:
	bool UpdateMouseEvent( bool isGroupevent = false );

public:
	bool Render();

private:
	void ChangeImgIndex( int imgindex, int curimgstate = 0 );
	void ChangeFrame();
	void Initialize();
	void Destroy();

private:
	ButtonStateMap           m_RadioButtonInfo;
	unicode::t_string		 m_Name;

	DWORD					m_NameColor;
	DWORD					m_NameBackColor;
	DWORD					m_CurImgIndex; 
	DWORD					m_CurImgState;
	DWORD					m_ImgWidth;
	DWORD					m_ImgHeight;
	DWORD					m_CurImgColor;
	HFONT					m_hTextFont;
	bool					m_bClickEffect;
	bool					m_bLockImage;
};

inline
void CNewUIRadioButton::ChangeText( unicode::t_string btname )
{
	m_Name = btname;
}
	
inline
void CNewUIRadioButton::ChangeTextBackColor( const DWORD bcolor )
{
	m_NameBackColor = bcolor;
}
	
inline
void CNewUIRadioButton::ChangeTextColor( const DWORD color )
{
	m_NameColor = color;
}
	
inline
	void CNewUIRadioButton::SetFont(HFONT hFont)
{
	m_hTextFont = hFont;
}

class CNewUIRadioGroupButton
{
public:
	CNewUIRadioGroupButton();
	virtual ~CNewUIRadioGroupButton();

public:
	void CreateRadioGroup( int radiocount, int imgindex, bool bFirstIndexBtnDown = true, 
							bool bMouseOnImage = false, bool bLockImage = false, bool bClickEffect = false );
	void ChangeRadioButtonInfo( bool iswidth, int x, int y, int sx, int sy, int iDistance = 1);

	void ChangeRadioText( list<unicode::t_string>& textlist );
	void ChangeFrame( int buttonIndex );
	void LockButtonindex( int buttonIndex );					
	void UnLockButtonIndex( int iButtonIndex );
	void SetFont( HFONT hFont, int iButtonIndex );
	void SetFont( HFONT hFont );
	void ChangeButtonState( BUTTON_STATE eventstate, int iButtonState );			
	void ChangeButtonState( int iBtnIndex, int iImgIndex, 
							BUTTON_STATE eventstate, int iButtonState);				
	POINT GetPos(int iButtonIndex);

public:
	void RegisterRadioButton( CNewUIRadioButton* button );
	void UnRegisterRadioButton();

public:
	const int GetCurButtonIndex();

public:
	int UpdateMouseEvent();

public:
	bool Render();
 
private:
	void SetCurButtonIndex( int index );
	void Initialize();
	void Destroy();

private:
	typedef list<CNewUIRadioButton*>      RadioButtonList;

private:
	RadioButtonList				m_RadioList;
	DWORD						m_CurButtonIndex;
	int							m_iButtonDistance;			
};

inline
void CNewUIRadioGroupButton::SetCurButtonIndex( int index )
{
	m_CurButtonIndex = index;
}

inline
const int CNewUIRadioGroupButton::GetCurButtonIndex()
{
	return m_CurButtonIndex;
}
















