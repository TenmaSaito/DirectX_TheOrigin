//==================================================================================
// 
// パーティクルクラスのソースファイル [particle.cpp]
// Author : TENMA SAITO
// Date   : 2026/5/23
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "particle.h"
#include "effect.h"
#include "manager.h"
#include "renderer.h"
#include "rand.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define MIN_LIFE		(1)			// エフェクトの最小寿命
#define MAX_LIFE		(50)		// エフェクトの最大寿命
#define MIN_SPEED		(0.1f)		// エフェクトの最小速度
#define MAX_SPEED		(5.0f)		// エフェクトの最大速度

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CParticle* CParticle::Create(const D3DXVECTOR3& pos,
	const int nLife,
	const float fRadius,
	const int nNumEffect,
	const float fRadianMin,
	const float fRadianMax)
{
	CParticle *pParticle;		// 生成したスコアへのポインタ

	if (CObject::GetNumAll() >= MAX_OBJECT)
	{ // オブジェクトの総数が配列の最大数だった場合
		// 生成せずにNULLを返す
		return nullptr;
	}

	// スコアを生成
	pParticle = new CParticle;
	if (pParticle == nullptr)
	{ // 生成失敗
		return nullptr;
	}

	// スコアを初期化
	pParticle->Init(pos, nLife, fRadius, nNumEffect, fRadianMin, fRadianMax);

	return pParticle;
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CParticle::CParticle(const int nPriority) : CObject(nPriority)
{
	// メンバ変数をクリア
	m_pos = VECTOR3_NULL;
	m_nLife = 0;		
	m_nNumEffect = 0;	
	m_fRadiusEffect = 0.0f;
	m_fRadianMin = 0.0f;
	m_fRadianMax = 0.0f;
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CParticle::~CParticle()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CParticle::Init(void)
{
	// 初期化結果を返す
	return S_OK;
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CParticle::Init(const D3DXVECTOR3 &pos,
	const int nLife,
	const float fRadius,
	const int nNumEffect,
	const float fRadianMin,
	const float fRadianMax)
{
	// 各変数を保存
	m_pos = pos;
	m_nLife = nLife;
	m_fRadiusEffect = fRadius;
	m_nNumEffect = nNumEffect;
	m_fRadianMin = fRadianMin;
	m_fRadianMax = fRadianMax;

	// 色を初期化
	m_color = Constant::White;

	// 初期化結果を返す
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CParticle::Uninit(void)
{
	// 親クラスの終了処理
	CObject::Release();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CParticle::Update(void)
{
	int nNumCreate = rand() % m_nNumEffect;		// エフェクトの発生数
	int nLife;			// エフェクトの寿命
	float fSpeed;		// エフェクトの速度
	float fRadian;		// エフェクトの角度
	float fRadius;		// エフェクトの半径
	D3DXVECTOR3 move;	// エフェクトの移動量
	CEffect *pEffect;	// 生成したエフェクトへのポインタ
	CRand *pRand = CRand::GetInstance();		// 乱数生成クラスのインスタンスへのポインタ

	for (int nCntEffect = 0; nCntEffect < nNumCreate; nCntEffect++)
	{
		// 寿命、速度、角度、半径をランダム設定
		nLife = pRand->Generate(MIN_LIFE, MAX_LIFE);
		fSpeed = pRand->Generate(MIN_SPEED, MAX_SPEED);
		fRadian = pRand->Generate(m_fRadianMin, m_fRadianMax);
		fRadius = m_fRadiusEffect * pRand->Generate(0.5f, 1.0f);

		// 速度と角度から移動量を求める
		move = D3DXVECTOR3(sinf(fRadian) * fSpeed, cosf(fRadian) * fSpeed, 0.0f);

		// エフェクト生成
		pEffect = CEffect::Create(m_pos, nLife, fRadius, move);
		if (pEffect != nullptr)
		{ // 生成に成功していたなら、色を変更
			pEffect->SetColor(m_color);
		}
	}

	// パーティクルの寿命を減らす
	m_nLife--;
	if (m_nLife <= 0)
	{ // 寿命が尽きたら消滅
		Uninit();
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CParticle::Draw(void)
{
}