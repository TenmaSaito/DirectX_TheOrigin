//==================================================================================
// 
// 爆発アニメーションクラスのヘッダーファイル [explosion.h]
// Author : TENMA SAITO
// Date   : 2026/5/11
// 
//==================================================================================
#ifndef _EXPLOSION_H_		// インクルードガード
#define _EXPLOSION_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "main.h"
#include "object2DAnim.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define DEFAULT_EXPLOSION_PRIORITY		(4)			// 爆発アニメーションの基本優先順位

//**********************************************************************************
// *** 爆発アニメーションクラス ***
//**********************************************************************************
class CExplosion : public CObject2DAnim
{
public:
	CExplosion(const int nPriority = DEFAULT_EXPLOSION_PRIORITY);
	~CExplosion();

	static HRESULT Load(void);
	static void Unload(void);
	static CExplosion *Create(const D3DXVECTOR3 &pos, const int nSpeedAnim);
	static CExplosion *Create(const D3DXVECTOR3 &pos, const D3DXVECTOR3 &rot, const int nSpeedAnim);

	HRESULT Init(void);
	HRESULT Init(const D3DXVECTOR3 &pos, const int nNumUAnim, const int nNumVAnim, const int nSpeedAnim);
	HRESULT Init(const D3DXVECTOR3 &pos, const D3DXVECTOR3 &rot, const int nNumUAnim, const int nNumVAnim, const int nSpeedAnim);
	void Uninit(void);
	void Update(void);
	void Draw(void);

private:
	static LPDIRECT3DTEXTURE9 m_pTexture;		// 共有テクスチャ
	int m_nCounterAnim;			// アニメーションカウント
	int m_nSpeedAnim;			// アニメーションスピード
};
#endif