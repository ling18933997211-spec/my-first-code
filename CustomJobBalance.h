#pragma once

#define CUSTOMJONBALANCEDATACNT			8

class CCustomJobBalance
{
public:
	CCustomJobBalance(void);
	~CCustomJobBalance(void);
	// ----
	// ----
	void Init();
	void LoadFile(char* script_file);//读取配置文档
	int JobBalance(int aIndex, int aTargetIndex,int AttackDamage);

	BOOL		m_bLoad;
	BOOL		m_bOpen;//是否开放
	int			m_Data[7][CUSTOMJONBALANCEDATACNT];
};

extern CCustomJobBalance gCustomJobBalance;//代表是全局变量