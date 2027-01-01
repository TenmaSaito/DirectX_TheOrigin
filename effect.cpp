//==================================================================================
// 
// エフェクトクラスのソースファイル [effect.cpp]
// Author : TENMA SAITO
// Date   : 2026/5/20
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "effect.h"
#include "manager.h"
#include "renderer.h"
#include "vec2math.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define INIT_WIDTH		(100)		// 初期の幅
#define INIT_HEIGHT		(100)		// 初期の高さ
#define TEX_PATH		"data/TEXTURE/effect000.jpg"		// エフェクトのテクスチャ

//**********************************************************************************
// *** 静的メンバ変数 ***
//**********************************************************************************
LPDIRECT3DTEXTURE9 CEffect::m_pTexture = nullptr;			// 共有テクスチャ

//==================================================================================
// --- テクスチャの読み込み処理 ---
//==================================================================================
HRESULT CEffect::Load(void)
{
	HRESULT hr = S_OK;		// 処理結果
	CRenderer *pRenderer = CManager::GetInstance()->GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();						// デバイスへのポインタ

	if (m_pTexture == nullptr)
	{ // テクスチャが生成されていなければ生成
		hr = D3DXCreateTextureFromFile(pDevice,
			TEX_PATH,
			&m_pTexture);
	}

	return hr;
}

//==================================================================================
// --- テクスチャの破棄処理 ---
//==================================================================================
void CEffect::Unload(void)
{
	// テクスチャの破棄
	if (m_pTexture != nullptr)
	{ // テクスチャが読み込まれていれば
		m_pTexture->Release();
		m_pTexture = nullptr;
	}
}

//==================================================================================
// --- エフェクトの生成処理 (位置、サイズ指定) ---
//==================================================================================
CEffect *CEffect::Create(const D3DXVECTOR3 &pos, const int nLife, const float fRadius, const D3DXVECTOR3 &move)
{
	CEffect *pEffect = nullptr;		// 生成したオブジェクトへのポインタ

	if (CObject::GetNumAll() >= MAX_OBJECT)
	{ // オブジェクトの総数が配列の最大数だった場合
		// 生成せずにNULLを返す
		return NULL;
	}

	// オブジェクトの生成
	pEffect = new CEffect;
	if (pEffect == nullptr)
	{ // 生成に失敗した場合、NULLを返す
		return nullptr;
	}

	// 初期化処理
	pEffect->Init(pos, nLife, fRadius, move);

	// テクスチャを適用
	pEffect->BindTexture(m_pTexture);

	return pEffect;
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CEffect::CEffect(const int nPriority) : CObject2D(nPriority)
{
	// メンバ変数をクリア
	m_move = VECTOR3_NULL;
	m_nLife = 0;
	m_fRadius = 0.0f;
	m_fDecreaseRadius = 0.0f;

	// タイプを指定
	SetType(TYPE_EFFECT);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CEffect::~CEffect()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CEffect::Init(const D3DXVECTOR3 &pos, const int nLife, const float fRadius, const D3DXVECTOR3 &move)
{
	HRESULT hr = S_OK;	// 関数の結果
	VERTEX_2D* pVtx = NULL;		// 頂点情報へのポインタ
	D3DXVECTOR2 size = {};		// ポリゴンサイズ
	CManager* pManager = CManager::GetInstance();		// マネージャへのポインタ

	// 親クラスの初期化
	hr = CObject2D::Init(pos, Vec2::ToSquareSize(fRadius));

	CObject2D::SetOffset(pManager->GetOffset());

	// 加速度を保存
	m_move = move;

	// 体力を設定
	m_nLife = nLife;

	// 半径を保存
	m_fRadius = fRadius;

	// 体力と半径から、各フレームの半径減少係数を求める
	m_fDecreaseRadius = m_fRadius / static_cast<float>(m_nLife);

	// 初期化結果を返す
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CEffect::Uninit(void)
{
	// 親クラスの終了処理
	CObject2D::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CEffect::Update(void)
{
	D3DXVECTOR3 pos = CObject2D::GetPosition();		// エフェクトの位置
	CManager *pManager = CManager::GetInstance();	// マネージャへのポインタ

	// エフェクトを移動
	pos += m_move;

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
	{ // 半径減少
		m_fRadius -= m_fDecreaseRadius;

		// 減少した半径を適用
		CObject2D::SetSize(Vec2::ToSquareSize(m_fRadius));
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CEffect::Draw(void)
{
	LPDIRECT3DDEVICE9 pDevice = CManager::GetInstance()->GetRenderer()->GetDevice();		// デバイスの取得

	// 加算合成開始
	pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);

	// 親クラスの描画処理
	CObject2D::Draw();

	// 加算合成終了
	pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
}