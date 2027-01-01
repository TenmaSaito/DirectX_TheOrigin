//==================================================================================
// 
// ゴールクラスのヘッダーファイル [goal.h]
// Author : TENMA SAITO
// Date   : 2026/5/11
// 
//==================================================================================
#ifndef _GOAL_H_		// インクルードガード
#define _GOAL_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "main.h"
#include "object2D.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************

//**********************************************************************************
// *** 背景クラス ***
//**********************************************************************************
class CGoal : public CObject2D
{
public:
	CGoal(const int nPriority = DEFAULT_OBJ_PRIORITY);
	~CGoal();

	static HRESULT Load(void);
	static void Unload(void);
	static CGoal *Create(const D3DXVECTOR3 &pos, const D3DXVECTOR2 &size);

	HRESULT Init(const D3DXVECTOR3 &pos, const D3DXVECTOR2 &size);
	void Uninit(void);
	void Update(void);
	void Draw(void);

private:
	static LPDIRECT3DTEXTURE9 m_pTexture;		// 共有テクスチャ
};
#endif