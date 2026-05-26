
#pragma once

#include "UIDefine.h"
#include "NewUICheckBox.h"

// 仅供调用,实际代码实现在静态库UIControl.lib中

class COptionButtonGroup
{
		
	typedef std::map<int, CCheckBox*>      OptionButtonMap;
	
	OptionButtonMap		m_mapOptionButton;
	int					m_iCurButtonIndex;
	POINT				m_Pos;				// 困摹

	void	SetCurOptionButton( int index );
public:
	COptionButtonGroup();
	virtual ~COptionButtonGroup();

	void	Release();
		
	void	CreateOptionButtonGroup(int iImgIndex, int iX, int iY, int iSizeX, int iSizeY, int iOptionButtonCount);
	void	AddOptionButtonInfo(int iOptionButtonIndex, int iX, int iY, const unicode::t_string &OptionButtonText);
	void	UpdateMouseEvent();
	void	SelectOptionButton(int iOptionButtonIndex);
	void	SetOptionButtonGroupPos(int iX, int iY);
	void	SetOptionButtonPos(int iOptionButtonIndex, int iX, int iY);
	int		GetOptionButtonIndex() { return m_iCurButtonIndex; };
	void	SetOptionButtonIndex(int iSelectOptionButton);
	void	Render();
};
