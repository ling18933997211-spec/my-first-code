#include "stdafx.h"
#include "GameServer.h"
#include "CustomJobBalance.h"


CCustomJobBalance gCustomJobBalance;
 
CCustomJobBalance::CCustomJobBalance(void)
{

}
CCustomJobBalance::~CCustomJobBalance(void)
{

}

int CCustomJobBalance::JobBalance(int aIndex, int aTargetIndex,int AttackDamage)
{
	_stCusObject *pCusObject = GetObjectStruct(aIndex);
	_stCusObject *pCusTargetObject = GetObjectStruct(aTargetIndex);
	if(!pCusObject || !pCusTargetObject)
	{
		return AttackDamage;//不改变伤害返回
	}
	if (*pCusObject->Type != OBJ_USER)//攻击的必须是玩家
	{
		return AttackDamage;//不改变伤害返回
	}
	if(this->m_bOpen == FALSE || this->m_bLoad == FALSE )
	{
#ifdef DEBUGMODE
		//printf("[伤害平衡-关闭了]\n");
#endif
		return AttackDamage;//不改变伤害返回
	}
	int Pos = -1;//指向对方
	if(*pCusTargetObject->Type == OBJ_MONSTER)//代表被攻击的时是怪物
	{
		Pos = CUSTOMJONBALANCEDATACNT-1;//因为最后一个数据是代表怪物的
	}
	else if (*pCusTargetObject->Type == OBJ_USER)//代表玩家
	{
		Pos = *pCusTargetObject->Class;//这个是玩家的职业,范围是0~6
	}

	if(Pos >=0 && Pos < CUSTOMJONBALANCEDATACNT)
	{
		//2020-12-28修改必须使用浮点数,不然相乘会超过DWORD上限,导致无法计算
#ifdef DEBUGMODE
		//printf("[伤害平衡-前] 序号 %d 帐号 %s 名称 %s 攻击 序号 %d 名称 %s [伤害 %d] 平衡设置数值[%d]\n",aIndex,pCusObject->AccountID,pCusObject->Name,aTargetIndex,pCusTargetObject->Name,AttackDamage,this->m_Data[*pCusObject->Class][Pos]);
#endif
		AttackDamage = (int)(((float)AttackDamage)*(((float)this->m_Data[*pCusObject->Class][Pos])/1000.0));//这样就可以提高或者降低玩家对指定职业和怪物的伤害
#ifdef DEBUGMODE
		//printf("[伤害平衡-后] 序号 %d 帐号 %s 名称 %s 攻击 序号 %d 名称 %s [伤害 %d] 平衡设置数值[%d]\n",aIndex,pCusObject->AccountID,pCusObject->Name,aTargetIndex,pCusTargetObject->Name,AttackDamage,this->m_Data[*pCusObject->Class][Pos]);
#endif
	}
	return AttackDamage;
}
void CCustomJobBalance::Init()
{
	for(int i=0;i<CUSTOMJONBALANCEDATACNT;i++)
	{
		for(int j = 0;j<7;j++)
			this->m_Data[j][i] = 1000;//基数是1000
	}
	this->m_bOpen = FALSE;//默认不开启

	this->LoadFile(JOBBALANCE_FILE_PATH);
}

void CCustomJobBalance::LoadFile(char* script_file)
{
	this->m_bLoad = FALSE;

	SMDFile = fopen(script_file, "r");
	
	if ( SMDFile == NULL )
	{
		fclose(SMDFile);
		LogAdd(LOADFILELOGMSG_FAIL, script_file);
		return ;	
	}

	int Token;
	
	while ( true )
	{
		Token = GetToken();
		
		if ( Token == 2 )
		{
			break;
		}
		
		if ( Token == 1 )
		{
			int st = TokenNumber;	// script_type
			
			if ( st == 0 )//家族是否开放
			{
				while ( true )
				{
					Token = GetToken();
					
					if ( Token == 0 )
					{
						if ( strcmp("end", TokenString) == 0 )
						{
							break;
						}
					}
					
					this->m_bOpen=TokenNumber;
				}
			}
			else if ( st == 1 )//
			{
				while ( true )
				{
					Token = GetToken();
					
					if ( Token == 0 )
					{
						if ( strcmp("end", TokenString) == 0 )
						{
							break;
						}
					}
					int t_Data[CUSTOMJONBALANCEDATACNT] = {1000};
					int Pos = TokenNumber;
					Token = GetToken();
					t_Data[0]=TokenNumber;
					Token = GetToken();
					t_Data[1]=TokenNumber;
					Token = GetToken();
					t_Data[2]=TokenNumber;
					Token = GetToken();
					t_Data[3]=TokenNumber;
					Token = GetToken();
					t_Data[4]=TokenNumber;
					Token = GetToken();
					t_Data[5]=TokenNumber;
					Token = GetToken();
					t_Data[6]=TokenNumber;
					Token = GetToken();
					t_Data[7]=TokenNumber;//结束后就别使用Token = GetToken();了

					if (Pos>=0 && Pos <7)//职业范围是0~6
					{
						for(int i=0;i<CUSTOMJONBALANCEDATACNT;i++)
						{
							this->m_Data[Pos][i] = t_Data[i];
						}
					}
				}
			}
			
		}
	}
	this->m_bLoad = TRUE;
	
	fclose(SMDFile);
	
	LogAdd(LOADFILELOGMSG_SUCCESS, script_file);

	return;
}