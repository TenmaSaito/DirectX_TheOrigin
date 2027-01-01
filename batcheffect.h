//==================================================================================
// 
// バッチ用エフェクトクラスのヘッダーファイル [batcheffect.h]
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

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define DEFAULT_EFFECT_RADIUS			(50.0f)					// バッチ用エフェクトの基本半径
#define DEFAULT_BATCHEFFECT_LIFE		(1)						// バッチ用エフェクトの基本寿命
#define DEFAULT_BATCHEFFECT_MOVE		(VECTOR3_NULL)		// バッチ用エフェクトの基本移動量

//**********************************************************************************
// *** バッチ用エフェクトクラス ***
//**********************************************************************************
class CBatchEffect
{
public:
	CBatchEffect(void);
	~CBatchEffect();

	static HRESULT Load(void);
	static void Unload(void);
	static CBatchEffect *Create(const D3DXVECTOR3 &pos,
		const int nLife = DEFAULT_BATCHEFFECT_LIFE,
		const float fRadius = DEFAULT_EFFECT_RADIUS,
		const D3DXVECTOR3 &move = DEFAULT_BATCHEFFECT_MOVE);
	HRESULT Init(const D3DXVECTOR3 &pos, const int nLife, const float fRadius, const D3DXVECTOR3 &move);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetVertex(VERTEX_2D *pVtx);
	void SetPosition(const D3DXVECTOR3 &position) { m_pos = position; }
	D3DXVECTOR3 GetPosition(void) const { return m_pos; }
	void SetMove(const D3DXVECTOR3 &move) { m_move = move; }
	D3DXVECTOR3 GetMove(void) const { return m_move; }
	void SetRotation(const D3DXVECTOR3 &rotation) { m_rot = rotation; }
	D3DXVECTOR3 GetRotation(void) const { return m_rot; }
	void SetLife(const int nLife) { m_nLife = nLife; }
	int GetLife(void) const { return m_nLife; }
	void SetFluction(const float fFluction) { m_fFluctRadius = fFluction; }
	float SetFluction(void) const { return m_fFluctRadius; }
	void SetDisp(const bool bDisp) { m_bDisp = true; }
	bool GetDisp(void) const { return m_bDisp; }
	void SetLength(const float fLength) { m_fLength = fLength; }
	float GetLength(void) const { return m_fLength; }

private:
	D3DXVECTOR3 m_pos;			// 位置
	D3DXVECTOR3 m_move;			// 移動量
	D3DXVECTOR3 m_rot;			// 角度
	int m_nLife;				// 体力
	float m_fFluctRadius;	// 半径の変動割合
	float m_fLength;		// 対角線の長さ
	bool m_bDisp;			// 描画の有無
};
#endif