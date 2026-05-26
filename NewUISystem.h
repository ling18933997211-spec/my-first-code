#pragma once

#include "UIDefine.h"

// 仅供调用,实际代码实现在静态库UIControl.lib中

class CNewUISystem
{
public:
	~CNewUISystem();
	static bool IsVisible(DWORD dwKey);
	static void Show(DWORD dwKey);
	static void Hide(DWORD dwKey);
	static void Toggle(DWORD dwKey);	//. Show <-> Hide
	static void HideAll();
	static void HideAllGroupA();
	static void HideAllGroupB();
};