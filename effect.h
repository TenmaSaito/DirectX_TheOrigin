//==================================================================================
// 
// エフェクトクラスのヘッダーファイル [effect.h]
// Author : TENMA SAITO
// Date   : 2026/5/20
// 
//==================================================================================
#ifndef _EFFECT_H_
#define _EFFECT_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "main.h"
#include "object2D.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define DEFAULT_EFFECT_RADIUS	(50.0f)					// エフェクトの基本半径
#define DEFAULT_EFFECT_LIFE		(1)						// エフェクトの基本寿命
#define DEFAULT_EFFECT_MOVE		(VECTOR3_NULL)		// エフェクトの基本移動量
#define DEFAULT_EFFECT_GRAVITY	(0.0f)				// エフェクトの基本重力

//**********************************************************************************
// *** エフェクトクラス ***
//**********************************************************************************
class CEffect : public CObject2D
{
public:
	CEffect(const int nPriority = DEFAULT_EFFECT_PRIORITY);
	~CEffect();

	static HRESULT Load(void);
	static void Unload(void);
	static CEffect *Create(const D3DXVECTOR3 &pos,
		const int nLife = DEFAULT_EFFECT_LIFE,
		const float fRadius = DEFAULT_EFFECT_RADIUS,
		const D3DXVECTOR3 &move = DEFAULT_EFFECT_MOVE);

	HRESULT Init(const D3DXVECTOR3 &pos,
		const int nLife, 
		const float fRadius, 
		const D3DXVECTOR3 &move);
	void Uninit(void);
	void Update(void);
	void Draw(void);

private:
	static LPDIRECT3DTEXTURE9 m_pTexture;		// 共有テクスチャ
	D3DXVECTOR3 m_move;			// 移動量
	int m_nLife;				// 体力
	float m_fRadius;			// 半径
	float m_fDecreaseRadius;	// 半径の減少割合
};
#endif