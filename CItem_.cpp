#include "stdafx.h"
#include "CustomClient.h"
#include "UIDefine.h"

CItem_::CItem_()
{
	Init();
}
CItem_::~CItem_()
{

}
void CItem_::Init()
{
	if (ItemInit)
	{
		ItemInit(this);
	}
}
BOOL CItem_::IsItem()
{
	if( Type < 0 ) return FALSE;

	return TRUE;
}
void CItem_::SetScriptData()
{
	if (GetItemScriptData)
	{
		m_pItemScriptData = GetItemScriptData(Type);
		if( m_pItemScriptData == NULL )
		{
			GetItemScriptData(0);//找不到数据就用编号0物品作为默认的数据
		}
	}
}
const CItemScriptData* CItem_::GetScriptData()
{
	if( m_pItemScriptData == NULL )
	{
		SetScriptData();
	}

	return m_pItemScriptData;
}
eITEM_CATEGORY CItem_::GetItemCategory()
{
	if (!IsItem())
	{
		return eITEM_CATEGORY_NONE;
	}
	return (eITEM_CATEGORY)GetScriptData()->m_byItemCategory;
}
eITEM_KIND_A CItem_::GetItemKindA()
{
	if (!IsItem())
	{
		return eITEM_GROUP_NONE;
	}
	return (eITEM_KIND_A)GetScriptData()->m_byItemKindA;
}
eITEM_KIND_B CItem_::GetItemKindB()
{
	if (!IsItem())
	{
		return eITEM_TYPE_NONE;
	}
	return (eITEM_KIND_B)GetScriptData()->m_byItemKindB;
}
BYTE CItem_::GetItemItemOverlap()
{
	if (!IsItem())
	{
		return 0;
	}
	if (GetScriptData()->m_byItemSlot >= 0  && GetScriptData()->m_byItemSlot < MAX_EQUIPMENT)//可穿戴的装备,除了弓箭弩箭都不可以叠加
	{
		if (Type != MAKE_ITEMNUM(4, 7) 
			&& Type != MAKE_ITEMNUM(4, 15) )
		{
			return 0;
		}
	}
	if ((eITEM_KIND_B)GetScriptData()->m_byItemKindB == eITEM_TYPE_GEM_BUNDLE)//宝石组合不能叠加
	{
		return 0;
	}
	if (Type == ILLUSION_JEWEL_ID)//幻化宝石无法叠加
	{
		return 0;
	}
	return GetScriptData()->m_byItemOverlap;
}
short CItem_::GetItemItemOverlapConvertType()
{
	if (!IsItem())
	{
		return -1;
	}
	return GetScriptData()->m_stItemOverlapConvertType;
}
eITEM_KIND_C CItem_::GetItemKindC()
{
	if (!IsItem())
	{
		return eITEM_KINDC_NONE;
	}
	return (eITEM_KIND_C)GetScriptData()->m_byItemKindC;
}
BYTE CItem_::GetLevel()const 
{
	return (this->Level>>3)&0xF;
};
BOOL CItem_::GetLuck()
{
	return (this->Level&7)>>2;
};
BOOL CItem_::GetSKill()
{
	return ((Level>>7)&1);
};
BYTE CItem_::GetOption3()
{
	return (this->Level&3) + 4*((this->Option1&64)/64);
};
BYTE CItem_::GetEX()const 
{
	return this->Option1 & 63;
};
//获得真实的卓越属性
BYTE CItem_::GetTrueExOpt()
{
	if (GetItemTrueExOpt)
	{
		return GetItemTrueExOpt(this);
	}
	return GetEX();
}
BYTE CItem_::GetSet()
{
	return ExtOption;
}