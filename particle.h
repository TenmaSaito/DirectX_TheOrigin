//==================================================================================
// 
// パーティクルクラスのヘッダーファイル [particle.h]
// Author : TENMA SAITO
// Date   : 2026/5/8
// 
//==================================================================================
#ifndef _PARTICLE_H_		// インクルードガード
#define _PARTICLE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "main.h"
#include "object.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define DEFAULT_PARTICLE_PRIORITY		(DEFAULT_EFFECT_PRIORITY)	// パーティクルの基本優先順位
#define DEFAULT_PARTICLE_NUM			(10)						// 一フレームに発生するのエフェクトの基本発生数
#define DEFAULT_PARTICLE_RADIUS			(10.0f)						// パーティクルのエフェクトの基本半径
#define DEFAULT_PARTICLE_RADIAN_MIN		(0.0f)						// パーティクルの基本最小発生角度
#define DEFAULT_PARTICLE_RADIAN_MAX		(D3DX_PI * 2.0f)			// パーティクルの基本最大発生角度

//**********************************************************************************
// *** パーティクルクラス ***
//**********************************************************************************
class CParticle : public CObject
{
public:
	CParticle(const int nPriority = DEFAULT_PARTICLE_PRIORITY);
	~CParticle();

	static CParticle *Create(const D3DXVECTOR3 &pos, 
		const int nLife,
		const float fRadius = DEFAULT_PARTICLE_RADIUS,
		const int nNumEffect = DEFAULT_PARTICLE_NUM,
		const float fRadianMin = DEFAULT_PARTICLE_RADIAN_MIN,
		const float fRadianMax = DEFAULT_PARTICLE_RADIAN_MAX);
	HRESULT Init(void);
	HRESULT Init(const D3DXVECTOR3 &pos, 
		const int nLife, 
		const float fRadius,
		const int nNumEffect,
		const float fRadianMin,
		const float fRadianMax);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetLife(const int nLife) { m_nLife = nLife; }
	int GetLife(void) const { return m_nLife; }
	void SetNumEffect(const int nNumEffect) { m_nNumEffect = nNumEffect; }
	int GetNumEffect(void) const { return m_nNumEffect; }
	void SetRadiusEffect(const float fRadius) { m_fRadiusEffect = fRadius; }
	float GetRadiusEffect(void) const { return m_fRadiusEffect; }
	void SetRadianMin(const float fRadian) { m_fRadianMin = fRadian; }
	float GetRadianMin(void) const { return m_fRadianMin; }
	void SetRadianMax(const float fRadian) { m_fRadianMax = fRadian; }
	float GetRadianMax(void) const { return m_fRadianMax; }
	void SetColor(const D3DXCOLOR &color) { m_color = color; }
	D3DXCOLOR GetColor(void) const { return m_color; }

private:
	D3DXVECTOR3 m_pos;		// パーティクルの位置
	D3DXCOLOR m_color;		// パーティクルの色
	int m_nLife;			// パーティクルの寿命
	int m_nNumEffect;		// 一フレームに発生するエフェクトの最大数
	float m_fRadiusEffect;	// 発生するエフェクトの基本半径
	float m_fRadianMin;		// 最小発生角度
	float m_fRadianMax;		// 最大発生角度
};
#endif