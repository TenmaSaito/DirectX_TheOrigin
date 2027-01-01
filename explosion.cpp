//==================================================================================
// 
// 爆発アニメーションクラスのヘッダーファイル [explosion.h]
// Author : TENMA SAITO
// Date   : 2026/5/11
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "explosion.h"
#include "manager.h"
#include "renderer.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define EXPLOSION_UNUM	(8)		// U座標のアニメーションの数
#define EXPLOSION_VNUM	(1)		// V座標のアニメーションの数
#define EXPLOSION_SPD	(6)		// アニメーション速度
#define TEX_PATH		"data/TEXTURE/explosion000.png"		// プレイヤーのテクスチャ

//**********************************************************************************
// *** 静的メンバ変数 ***
//**********************************************************************************
LPDIRECT3DTEXTURE9 CExplosion::m_pTexture = NULL;		// 共有テクスチャ

//==================================================================================
// --- テクスチャの読み込み処理 ---
//==================================================================================
HRESULT CExplosion::Load(void)
{
	HRESULT hr = S_OK;		// 処理結果
	CRenderer *pRenderer = CManager::GetInstance()->GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();						// デバイスへのポインタ

	if (m_pTexture == nullptr)
	{ // テクスチャが生成されていなければ
		hr = D3DXCreateTextureFromFile(pDevice,
			TEX_PATH,
			&m_pTexture);
	}

	return hr;
}

//==================================================================================
// --- テクスチャの破棄処理 ---
//==================================================================================
void CExplosion::Unload(void)
{
	// テクスチャの破棄
	if (m_pTexture != nullptr)
	{ // テクスチャが読み込まれていれば
		m_pTexture->Release();
		m_pTexture = nullptr;
	}
}

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CExplosion *CExplosion::Create(const D3DXVECTOR3 &pos, const int nSpeedAnim)
{
	CExplosion *pExplosion = nullptr;		// 生成した爆発アニメーションへのポインタ

	if (CObject::GetNumAll() >= MAX_OBJECT)
	{ // オブジェクトの総数が配列の最大数だった場合
		// 生成せずにNULLを返す
		return NULL;
	}

	// オブジェクトの生成
	pExplosion = new CExplosion;
	if (pExplosion == NULL)
	{ // 生成に失敗した場合、NULLを返す
		return NULL;
	}

	// 初期化処理
	pExplosion->Init(pos, EXPLOSION_UNUM, EXPLOSION_VNUM, nSpeedAnim);

	// テクスチャを紐づけ
	pExplosion->BindTexture(m_pTexture);

	return pExplosion;
}

//==================================================================================
// --- 生成処理 (オーバーロード) ---
//==================================================================================
CExplosion *CExplosion::Create(const D3DXVECTOR3 &pos, const D3DXVECTOR3 &rot, const int nSpeedAnim)
{
	CExplosion* pExplosion = nullptr;		// 生成した爆発アニメーションへのポインタ

	if (CObject::GetNumAll() >= MAX_OBJECT)
	{ // オブジェクトの総数が配列の最大数だった場合
		// 生成せずにNULLを返す
		return NULL;
	}

	// オブジェクトの生成
	pExplosion = new CExplosion;
	if (pExplosion == NULL)
	{ // 生成に失敗した場合、NULLを返す
		return NULL;
	}

	// 初期化処理
	pExplosion->Init(pos, rot, EXPLOSION_UNUM, EXPLOSION_VNUM, nSpeedAnim);

	// テクスチャを紐づけ
	pExplosion->BindTexture(m_pTexture);

	return pExplosion;
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CExplosion::CExplosion(const int nPriority) : CObject2DAnim(nPriority)
{
	// メンバ変数をクリア
	m_nCounterAnim = 0;
	m_nSpeedAnim = 0;
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CExplosion::~CExplosion()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CExplosion::Init(void)
{
	HRESULT hr = S_OK;	// 関数の結果

	// 親クラスの初期化
	hr = CObject2DAnim::Init();

	// アニメーション速度を設定
	m_nSpeedAnim = EXPLOSION_SPD;

	// 初期化結果を返す
	return hr;
}

//==================================================================================
// --- 初期化処理 (位置指定) ---
//==================================================================================
HRESULT CExplosion::Init(const D3DXVECTOR3 &pos, const int nNumUAnim, const int nNumVAnim, const int nSpeedAnim)
{
	HRESULT hr = S_OK;	// 関数の結果

	// 親クラスの初期化
	hr = CObject2DAnim::Init(pos, nNumUAnim, nNumVAnim);

	// アニメーション速度を設定
	m_nSpeedAnim = nSpeedAnim;

	// 初期化結果を返す
	return hr;
}

//==================================================================================
// --- 初期化処理 (位置,角度指定) ---
//==================================================================================
HRESULT CExplosion::Init(const D3DXVECTOR3 &pos, const D3DXVECTOR3 &rot, const int nNumUAnim, const int nNumVAnim, const int nSpeedAnim)
{
	HRESULT hr = S_OK;	// 関数の結果

	// 親クラスの初期化
	hr = CObject2DAnim::Init(pos, rot, nNumUAnim, nNumVAnim);

	// アニメーション速度を設定
	m_nSpeedAnim = nSpeedAnim;

	// 初期化結果を返す
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CExplosion::Uninit(void)
{
	// 親クラスの終了
	CObject2DAnim::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CExplosion::Update(void)
{
	// テクスチャアニメーション
	m_nCounterAnim++;
	if (m_nCounterAnim % m_nSpeedAnim == 0)
	{ // アニメーションカウントが基準に達したら
		int nPatternAnim = CObject2DAnim::GetPatternAnim();		// 現在のアニメーションNo
		int nUVAnim = CObject2DAnim::GetNumUVAnim();			// 最大アニメーションNo

		// アニメーションNoを1進める
		nPatternAnim++;
		if (nPatternAnim != nUVAnim)
		{ // アニメーションが終了していなければ
			// アニメーションNoを適用
			CObject2DAnim::SetPatternAnim(nPatternAnim);
		}
		else
		{ // アニメーション終了時、破棄
			Uninit();
		}
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CExplosion::Draw(void)
{
	// 親クラスの描画
	CObject2DAnim::Draw();
}