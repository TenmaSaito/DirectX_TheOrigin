//==================================================================================
// 
// 現実逃避クラスのソースファイル [escape.cpp]
// Author : TENMA SAITO
// Date   : 2026/5/20
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "escape.h"
#include "manager.h"
#include "renderer.h"
#include "vec2math.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define TEX_PATH		"data/TEXTURE/escape.png"		// escapeのテクスチャ
#define SIZE_INCREASE	(1.02f)		// サイズの増加割合
#define ALPHA_DECREASE	(0.93f)		// α値の減少割合

//**********************************************************************************
// *** 静的メンバ変数 ***
//**********************************************************************************
LPDIRECT3DTEXTURE9 CEscape::m_apTexture[TYPE_MAX] = {};			// 共有テクスチャ
const char* CEscape::m_apTexturePath[TYPE_MAX] =				// テクスチャパス
{
	"data/TEXTURE/escape.png",			// 現実逃避テクスチャ
	"data/TEXTURE/near_escape.png",		// ギリ現実逃避テクスチャ
};

//==================================================================================
// --- テクスチャの読み込み処理 ---
//==================================================================================
HRESULT CEscape::Load(void)
{
	HRESULT hr = S_OK;		// 処理結果
	CRenderer *pRenderer = CManager::GetInstance()->GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();						// デバイスへのポインタ

	for (int nCntTexture = 0; nCntTexture < TYPE_MAX; nCntTexture++)
	{
		if (m_apTexture[nCntTexture] == nullptr)
		{ // テクスチャが生成されていなければ生成
			hr = D3DXCreateTextureFromFile(pDevice,
				m_apTexturePath[nCntTexture],
				&m_apTexture[nCntTexture]);
		}
	}

	return hr;
}

//==================================================================================
// --- テクスチャの破棄処理 ---
//==================================================================================
void CEscape::Unload(void)
{
	// テクスチャの破棄
	for (int nCntTexture = 0; nCntTexture < TYPE_MAX; nCntTexture++)
	{
		if (m_apTexture[nCntTexture] != nullptr)
		{ // テクスチャが読み込まれていれば
			m_apTexture[nCntTexture]->Release();
			m_apTexture[nCntTexture] = nullptr;
		}
	}
}

//==================================================================================
// --- 生成処理 (位置、サイズ指定) ---
//==================================================================================
CEscape *CEscape::Create(const D3DXVECTOR3& pos, const TYPE type, const int nLife, const D3DXVECTOR2 &size)
{
	CEscape *pEffect = nullptr;		// 生成したオブジェクトへのポインタ

	if (CObject::GetNumAll() >= MAX_OBJECT)
	{ // オブジェクトの総数が配列の最大数だった場合
		// 生成せずにNULLを返す
		return NULL;
	}

	// オブジェクトの生成
	pEffect = new CEscape;
	if (pEffect == nullptr)
	{ // 生成に失敗した場合、NULLを返す
		return nullptr;
	}

	// 初期化処理
	pEffect->Init(pos, nLife, size);

	// テクスチャを適用
	pEffect->BindTexture(m_apTexture[type]);

	return pEffect;
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CEscape::CEscape(const int nPriority) : CObject2D(nPriority)
{
	// メンバ変数をクリア
	m_nLife = 0;
	m_size = D3DXVECTOR2(0.0f, 0.0f);
	m_fIncreaseSize = 0.0f;

	// タイプを指定
	SetType(TYPE_EFFECT);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CEscape::~CEscape()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CEscape::Init(const D3DXVECTOR3& pos, const int nLife, const D3DXVECTOR2 &size)
{
	HRESULT hr = S_OK;	// 関数の結果
	VERTEX_2D* pVtx = NULL;		// 頂点情報へのポインタ
	CManager *pManager = CManager::GetInstance();		// マネージャへのポインタ
	float fPixelNum = size.x * size.y;		// ピクセル数

	// 親クラスの初期化
	hr = CObject2D::Init(pos, size);

	// オフセット設定
	CObject2D::SetOffset(pManager->GetOffset());

	// 体力を設定
	m_nLife = nLife;

	// 半径を保存
	m_size = size;

	// 体力と半径から、各フレームのサイズ増加係数を求める
	m_fIncreaseSize = fPixelNum / static_cast<float>(m_nLife);

	// 初期化結果を返す
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CEscape::Uninit(void)
{
	// 親クラスの終了処理
	CObject2D::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CEscape::Update(void)
{
	D3DXVECTOR3 pos = CObject2D::GetPosition();		// 位置
	D3DXCOLOR color = CObject2D::GetColor();		// 色
	CManager *pManager = CManager::GetInstance();		// マネージャへのポインタ

	// 位置を適用
	CObject2D::SetPosition(pos);
	CObject2D::SetOffset(pManager->GetOffset());

	// 体力を減らす
	m_nLife--;
	if (m_nLife <= 0)
	{ // 寿命が尽きた場合、消滅
		Uninit();
	}
	else
	{ // サイズアップ
		m_size *= SIZE_INCREASE;

		// 透明度を上げる
		color.a *= ALPHA_DECREASE;

		// 減少した半径を適用
		CObject2D::SetSize(m_size);

		// 色を適用
		CObject2D::SetColor(color);
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CEscape::Draw(void)
{
	// 親クラスの描画処理
	CObject2D::Draw();
}