
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <windows.h>
#include "NewUICheckBox.h"
#include "NewUIOptionButton.h"
#include "NewUIComboBox.h"
#include "UIControls.h"

// 仅供调用,实际代码实现在静态库UIControl.lib中

const int ALL_CHARACTER_ = -1;	

struct stUIText
{
	int iPosX;
	int iPosY;
	bool bBold;
	BYTE btSort;
	unicode::t_string	t_strString;
};

struct stUIImage
{
	int iPosX;
	int iPosY;
	float fWidth;
	float fHeight;
	GLuint uiImageType;
};

typedef std::map<int, CCheckBox*>			MapCheckBox; 
typedef std::map<int, COptionButtonGroup*>	MapOptionButtonGroup;//联系到一起的
typedef std::map<int, CUITextInputBox*>		MapTextInputBox;
typedef std::map<int, CNewUIButton*>		MapButton;
typedef std::map<int, CNewUIComboBox*>		MapComboBox;
typedef std::map<int, stUIText*>			MapText;
typedef std::map<int, stUIImage*>			MapImage;

class CNewUIControl
{
public:
	CNewUIControl();
	virtual ~CNewUIControl();
	void Release();
	virtual void SetClass(int iClass) = 0;
	void AddCheckBoxMap(int imgindex, int x, int y, int sx, int sy, const unicode::t_string &checkBoxText, int checkBoxIndex);
	void AddCheckBoxMap(int imgindex, int x, int y, int sx, int sy, bool bBold,DWORD dwTextColor, const string &checkBoxText, int checkBoxIndex);
	void AddTextInputMap(int iPos_x, int iPos_y, int iWidth, int iHeight, int iMaxLength, UIOPTIONS Option, const unicode::t_string &t_strInputText, int iTextInputIndex);
	//bOverflg 说明按钮有3层,鼠标放上去去有变暗  bClickEffect是按下有动画有改变 bMoveText是文字稍微变高一些 bBold代表是文字是粗体  t_strButtonToolTipText是鼠标放上去的提示文字
	void AddButtonMap(int iImgindex, int iPos_x, int iPos_y, int iWidth, int iHeight, bool bOverflg, bool bLockImage, bool bClickEffect , bool bMoveText, const unicode::t_string &t_strButtonText,const unicode::t_string &t_strButtonToolTipText, int iButtonIndex);
	void AddButtonMap(int iImgindex, int iPos_x, int iPos_y, int iWidth, int iHeight, bool bOverflg, bool bLockImage, bool bClickEffect , bool bMoveText, bool bBold,DWORD dwTextColor,const unicode::t_string &t_strButtonText,const unicode::t_string &t_strButtonToolTipText, int iButtonIndex);
	void AddTextMap(int iPos_x, int iPos_y, const unicode::t_string &t_strText, int iTextIndex, bool btSort = RT3_SORT_LEFT, bool bBold = false);
	void AddImageMap(GLuint uiImageType, int iPos_x, int iPos_y, float fWidth, float fHeight, int iImageIndex);
	void AddOptionButtonMapInGroup(int imgindex, int iPos_x, int iPos_y,int sx, int sy, int iOptionButtonNumber, int iOptionButtonGruopIndex);
	void AddOptionButtonMap(int iOptionButtonIndex, int iPos_x, int iPos_y, const unicode::t_string &strOptionButtonText, int iOptionButtonGroupIndex);
	void AddComoboxMap(int iX, int iY, int iType ,int iMaxRowCount,int dwTextColor,int dwBackColor,int dwSelectColor,int iComboxIndex);
	void AddComoboxTextData(const char* szSetText,int iValue, int iComboxIndex);
	void AddComoboxInitTextData(const char* szSetText,int iValue, int iComboxIndex);
	//把加好的控件再根据不同的职业要求加入到区分职业的容器内,比如从m_mapButton加入到m_mapButtonByClass内,iClassIndex设置ALL_CHARACTER_就是支持所有职业
	void AddCheckBoxMapByClass(int iClassIndex, int iCheckBoxIndex);
	void AddTextInputMapByClass(int iClassIndex, int iTextInputIndex);
	void AddButtonMapByClass(int iClassIndex, int iButtonIndex);
	void AddTextMapByClass(int iClassIndex, int iTextIndex);
	void AddImageMapByClass(int iClassIndex, int iImageIndex);
	void AddOptionButtonGroupMapByClass(int iClassIndex, int iImageIndex);
	void AddComboBoxMapByClass(int iClassIndex, int iImageIndex);
	//
	static void RenderButtonImageColor(CNewUIButton* stButton,DWORD Color);
	//
	bool GetCheckBoxValue(int CheckBoxIndex, bool bAllCharacter = true);
	void SetCheckBoxValue(int CheckBoxIndex, bool bSelected, bool bAllCharacter = true);
	int GetComboBoxValue(int ComboBoxIndex, bool bAllCharacter = true);
	void SetComboBoxValue(int ComboBoxIndex, int iValue, bool bAllCharacter = true);
	int  GetOptionButtonValue(int OptionBoxIndex, bool bAllCharacter = true);
	void SetOptionButtonValue(int OptionBoxIndex, int iSelectOptionIndex, bool bAllCharacter = true);
	int	 GetInputBoxNumber(int TextInputIndex, bool bAllCharacter = true);
	void GetInputBoxText(int TextInputIndex, unicode::t_char* szInputBox, bool bAllCharacter = true);
	void SetInputBoxNumber(int TextInputIndex, int iNum, bool bAllCharacter = true);
	void SetInputBoxText(int TextInputIndex, const unicode::t_char* szSetInputBoxText, bool bAllCharacter = true);
	//
	bool HaveFocus(bool bAllCharacter = true);
	//
	CNewUIButton * GetButtonObj(int Index, bool bAllCharacter = true);	
	CCheckBox * GetCheckBoxObj(int Index, bool bAllCharacter = true);	
	CNewUIComboBox * GetComboBoxObj(int Index, bool bAllCharacter = true);	
	//
protected:
	int							m_iMyClass;	//当前使用的角色
	int							m_iNumCurOpenTab;												//TAB选项当前用的序号,默认是0 和下面的一起用
	CNewUIRadioGroupButton		m_BtnTab;
	MapCheckBox					m_mapCheckBox,			m_mapCheckBoxByClass[MAX_CLASS];		// 
	MapOptionButtonGroup		m_mapOptionButtonGroup,	m_mapOptionButtonGroupByClass[MAX_CLASS];	// 多个选项选中一个后其他的关闭选中
	MapTextInputBox				m_mapTextInputBox,		m_mapTextInputBoxByClass[MAX_CLASS];	//   
	MapButton					m_mapButton,			m_mapButtonByClass[MAX_CLASS];			// 
	MapText						m_mapText,				m_mapTextByClass[MAX_CLASS];			//   
	MapImage					m_mapImage,				m_mapImageByClass[MAX_CLASS];			//   
	MapComboBox					m_mapComboBox,			m_mapComboBoxByClass[MAX_CLASS];

};

// 注意这些控件都可以单独使用,我这里只是为了使用方便所以把控件和容器结合在一起了
// 每个控件怎么请自己看控件的头文件,自己研究
// 为了方便用户为把button类的使用代码列出来,别的代码仍然是隐藏到lib库里.

/*
void CNewUIControl::AddButtonMap(int iImgindex, int iPos_x, int iPos_y, int iWidth, int iHeight, bool bOverflg, bool bLockImage, bool bClickEffect , bool bMoveText, bool bBold,DWORD dwTextColor,const string &t_strButtonText,const string &t_strButtonToolTipText, int iButtonIndex)
{
	CNewUIButton *pButton = new CNewUIButton;
	pButton->ChangeButtonImgState(true, iImgindex, bOverflg, bLockImage, bClickEffect);
	pButton->ChangeButtonInfo( iPos_x, iPos_y, iWidth, iHeight );
	pButton->ChangeText(t_strButtonText);
	pButton->ChangeToolTipText(t_strButtonToolTipText, true);
	if(bMoveText)
	pButton->MoveTextPos(0, -1);
	//
	if (bBold)			pButton->SetFont(g_hFontBold);
	else				pButton->SetFont(g_hFont);

	if ((dwTextColor&0XFFFFFF) != 0)	pButton->ChangeTextColor(dwTextColor);
	//
	//pButton->ChangeImgColor(BUTTON_STATE_LOCK,_ARGB(0XFF,0XEE,0XB4,0XB4));//棕红
	pButton->ChangeImgColor(BUTTON_STATE_LOCK,_ARGB(0XFF,150,150,150));//灰色

	this->m_mapButton.insert(make_pair(iButtonIndex, pButton));
}
*/