#pragma once

#include "NewUIBase.h"

// 仅供调用,实际代码实现在静态库UIControl.lib中
// 注意有些函数是无效的
class CNewUIManager
{
	
public:
	CNewUIManager();
	~CNewUIManager();

	void AddUIObj(DWORD dwKey, CNewUIObj* pUIObj);
	void RemoveUIObj(DWORD dwKey);
	void RemoveUIObj(CNewUIObj* pUIObj);
	void RemoveAllUIObjs();

	void ReleaseAllUIObj();

	CNewUIObj* FindUIObj(DWORD dwKey);

	bool UpdateMouseEvent();
	bool UpdateKeyEvent();
	bool Update();
	bool Render();

	CNewUIObj* GetActiveMouseUIObj();
	CNewUIObj* GetActiveKeyUIObj();
	void ResetActiveUIObj();

	bool IsInterfaceVisible(DWORD dwKey);
	bool IsInterfaceEnabled(DWORD dwKey);

	void ShowInterface(DWORD dwKey, bool bShow = true);

	void EnableInterface(DWORD dwKey, bool bEnable = true);
	void ShowAllInterfaces(bool bShow = true);
	void EnableAllInterfaces(bool bEnable = true);

protected:
	static bool CompareLayerDepth(INewUIBase* pObj1,INewUIBase* pObj2);
	static bool CompareLayerDepthReverse(INewUIBase* pObj1,INewUIBase* pObj2);
	static bool CompareKeyEventOrder(INewUIBase* pObj1,INewUIBase* pObj2);
};
