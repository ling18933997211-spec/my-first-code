#pragma once

// 仅供调用,实际代码实现在静态库UIControl.lib中
// 注意有些函数是无效的
#define INVENTORY_CAMERA_Z_ORDER			8.6f								//背包使用
#define INVENTORY_TOOLTIP_CAMERA_Z_ORDER	(INVENTORY_CAMERA_Z_ORDER+0.1f)		//背包物品属性使用
#define ITEMHOTKEYNUMBER_CAMERA_Z_ORDER		11.f								//快捷栏技能属性介绍使用
#define ITEM_DOWNOFMESSAGEBOX_Z_ORDER		10.6f								//X店显示物品属性使用


typedef void (*UI_2DEFFECT_CALLBACK)(LPVOID pClass, DWORD dwParamA, DWORD dwParamB);

class INewUI3DRenderObj
{
public:
	virtual void Render3D() = 0;
	virtual bool IsVisible() const = 0;
};
class CNewUIManager;
class CNewUI3DRenderMng  
{
public:
	CNewUI3DRenderMng();
	virtual ~CNewUI3DRenderMng();

	bool Create(CNewUIManager* pNewUIMng);
	void Release();

	void Add3DRenderObj(INewUI3DRenderObj* pObj, float fZOrder = INVENTORY_CAMERA_Z_ORDER);
	void Remove3DRenderObj(INewUI3DRenderObj* pObj);
	void RemoveAll3DRenderObjs();

	void RenderUI2DEffect(float fZOrder, UI_2DEFFECT_CALLBACK pCallbackFunc, LPVOID pClass, DWORD dwParamA, DWORD dwParamB);
	void DeleteUI2DEffectObject(UI_2DEFFECT_CALLBACK pCallbackFunc);
};
