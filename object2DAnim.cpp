//==================================================================================
// 
// オブジェクト2Dクラスのソースファイル [object2D.cpp]
// Author : TENMA SAITO
// Date   : 2026/5/11
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object2DAnim.h"
#include "manager.h"
#include "renderer.h"
#include "input.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define INIT_POS		VECTOR3_NULL		// 初期位置
#define INIT_ROT		VECTOR3_NULL		// 初期角度
#define INIT_COLOR		Constant::White		// 初期カラー
#define INIT_WIDTH		(100)		// 初期の幅
#define INIT_HEIGHT		(100)		// 初期の高さ
#define INIT_UNUM		(1)			// 初期のU座標のアニメーション数
#define INIT_VNUM		(1)			// 初期のV座標のアニメーション数

//==================================================================================
// --- オブジェクト2Dの生成処理 ---
//==================================================================================
CObject2DAnim *CObject2DAnim::Create(const D3DXVECTOR3 &pos, const int nNumUAnim, const int nNumVAnim)
{
	CObject2DAnim *pObject2DAnim = NULL;		// 生成したオブジェクトへのポインタ

	if (CObject::GetNumAll() >= MAX_OBJECT)
	{ // オブジェクトの総数が配列の最大数だった場合
		// 生成せずにNULLを返す
		return NULL;
	}

	// オブジェクトの生成
	pObject2DAnim = new CObject2DAnim;
	if (pObject2DAnim == NULL)
	{ // 生成に失敗した場合、NULLを返す
		return NULL;
	}

	// 初期化処理
	pObject2DAnim->Init(pos, nNumUAnim, nNumVAnim);

	return pObject2DAnim;
}

//==================================================================================
// --- オブジェクト2Dの生成処理 (位置と角度指定) ---
//==================================================================================
CObject2DAnim *CObject2DAnim::Create(const D3DXVECTOR3 &pos, const D3DXVECTOR3 &rot, const int nNumUAnim, const int nNumVAnim)
{
	CObject2DAnim *pObject2DAnim = NULL;		// 生成したオブジェクトへのポインタ

	if (CObject::GetNumAll() >= MAX_OBJECT)
	{ // オブジェクトの総数が配列の最大数だった場合
		// 生成せずにNULLを返す
		return NULL;
	}

	// オブジェクトの生成
	pObject2DAnim = new CObject2DAnim;
	if (pObject2DAnim == NULL)
	{ // 生成に失敗した場合、NULLを返す
		return NULL;
	}

	// 初期化処理
	pObject2DAnim->Init(pos, rot, nNumUAnim, nNumVAnim);

	return pObject2DAnim;
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CObject2DAnim::CObject2DAnim(const int nPriority) : CObject(nPriority)
{
	// メンバ変数をクリア
	m_pVtxBuff = NULL;
	m_pTexture = NULL;
	m_pos = VECTOR3_NULL;
	m_rot = VECTOR3_NULL;
	m_size = VECTOR2_NULL;
	m_uvSize = VECTOR2_NULL;
	m_col = Constant::ZeroCol;
	m_fLength = 0.0f;
	m_fAngle = 0.0f;
	m_nPatternAnim = 0;
	m_nNumUAnim = 0;
	m_nNumVAnim = 0;
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CObject2DAnim::~CObject2DAnim()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CObject2DAnim::Init(void)
{
	HRESULT hr;					// テクスチャ読み込みの判定
	VERTEX_2D *pVtx = NULL;		// 頂点情報へのポインタ
	CRenderer *pRenderer = CManager::GetInstance()->GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ

	// 各変数の初期化
	m_pos = INIT_POS;					// 位置
	m_rot = INIT_ROT;					// 角度
	m_col = INIT_COLOR;					// 色
	m_nNumUAnim = INIT_UNUM;			// U座標のアニメーション数 
	m_nNumVAnim = INIT_VNUM;			// V座標のアニメーション数 
	m_size = D3DXVECTOR2(INIT_WIDTH, INIT_HEIGHT);		// サイズ
	m_uvSize = D3DXVECTOR2(INIT_WIDTH, INIT_HEIGHT);	// テクスチャのサイズ

	// 頂点バッファ作成
	hr = pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&m_pVtxBuff,
		NULL);

	if (FAILED(hr))
	{ // 頂点バッファの生成に失敗した場合、エラーを返す
		return hr;
	}

	// 対角線の長さと角度を求める
	m_fLength = sqrtf(powf(INIT_WIDTH, 2) + powf(INIT_HEIGHT, 2)) * 0.5f;
	m_fAngle = atan2f(INIT_WIDTH, INIT_HEIGHT);

	// 頂点バッファをロック
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// 頂点座標設定
	pVtx[0].pos.x = m_pos.x + sinf(D3DX_PI + m_fAngle) * m_fLength;
	pVtx[0].pos.y = m_pos.y + cosf(D3DX_PI + m_fAngle) * m_fLength;
	pVtx[0].pos.z = 0.0f;

	pVtx[1].pos.x = m_pos.x + sinf(D3DX_PI - m_fAngle) * m_fLength;
	pVtx[1].pos.y = m_pos.y + cosf(D3DX_PI - m_fAngle) * m_fLength;
	pVtx[1].pos.z = 0.0f;

	pVtx[2].pos.x = m_pos.x + sinf(-m_fAngle) * m_fLength;
	pVtx[2].pos.y = m_pos.y + cosf(-m_fAngle) * m_fLength;
	pVtx[2].pos.z = 0.0f;

	pVtx[3].pos.x = m_pos.x + sinf(m_fAngle) * m_fLength;
	pVtx[3].pos.y = m_pos.y + cosf(m_fAngle) * m_fLength;
	pVtx[3].pos.z = 0.0f;

	// 座標変換用変数設定
	pVtx[0].rhw = 1.0f;
	pVtx[1].rhw = 1.0f;
	pVtx[2].rhw = 1.0f;
	pVtx[3].rhw = 1.0f;

	// 頂点カラー設定
	pVtx[0].col = m_col;
	pVtx[1].col = m_col;
	pVtx[2].col = m_col;
	pVtx[3].col = m_col;

	// テクスチャ座標設定
	pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
	pVtx[1].tex = D3DXVECTOR2(1.0f / (float)m_nNumUAnim, 0.0f);
	pVtx[2].tex = D3DXVECTOR2(0.0f, 1.0f / (float)m_nNumVAnim);
	pVtx[3].tex = D3DXVECTOR2(1.0f / (float)m_nNumUAnim, 1.0f / (float)m_nNumVAnim);

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();

	// 初期化結果を返す
	return hr;
}

//==================================================================================
// --- 初期化処理 (位置指定) ---
//==================================================================================
HRESULT CObject2DAnim::Init(const D3DXVECTOR3 &pos, const int nNumUAnim, const int nNumVAnim)
{
	HRESULT hr;					// テクスチャ読み込みの判定
	VERTEX_2D *pVtx = NULL;		// 頂点情報へのポインタ
	CRenderer *pRenderer = CManager::GetInstance()->GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ

	// 各変数の初期化
	m_rot = INIT_ROT;					// 角度
	m_col = INIT_COLOR;					// 色
	m_size = D3DXVECTOR2(INIT_WIDTH, INIT_HEIGHT);		// サイズ

	// 引数を保存
	m_pos = pos;		// 位置
	m_nNumUAnim = nNumUAnim;			// U座標のアニメーション数 
	m_nNumVAnim = nNumVAnim;			// V座標のアニメーション数
	m_uvSize = D3DXVECTOR2(1.0f / (float)nNumUAnim, 1.0f / (float)nNumVAnim);	// テクスチャのサイズ

	// 頂点バッファ作成
	hr = pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&m_pVtxBuff,
		NULL);

	if (FAILED(hr))
	{ // 頂点バッファの生成に失敗した場合、エラーを返す
		return hr;
	}

	// 対角線の長さと角度を求める
	m_fLength = sqrtf(powf(INIT_WIDTH, 2) + powf(INIT_HEIGHT, 2)) * 0.5f;
	m_fAngle = atan2f(INIT_WIDTH, INIT_HEIGHT);

	// 頂点バッファをロック
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// 頂点座標設定
	pVtx[0].pos.x = m_pos.x + sinf(D3DX_PI + m_fAngle) * m_fLength;
	pVtx[0].pos.y = m_pos.y + cosf(D3DX_PI + m_fAngle) * m_fLength;
	pVtx[0].pos.z = 0.0f;

	pVtx[1].pos.x = m_pos.x + sinf(D3DX_PI - m_fAngle) * m_fLength;
	pVtx[1].pos.y = m_pos.y + cosf(D3DX_PI - m_fAngle) * m_fLength;
	pVtx[1].pos.z = 0.0f;

	pVtx[2].pos.x = m_pos.x + sinf(-m_fAngle) * m_fLength;
	pVtx[2].pos.y = m_pos.y + cosf(-m_fAngle) * m_fLength;
	pVtx[2].pos.z = 0.0f;

	pVtx[3].pos.x = m_pos.x + sinf(m_fAngle) * m_fLength;
	pVtx[3].pos.y = m_pos.y + cosf(m_fAngle) * m_fLength;
	pVtx[3].pos.z = 0.0f;

	// 座標変換用変数設定
	pVtx[0].rhw = 1.0f;
	pVtx[1].rhw = 1.0f;
	pVtx[2].rhw = 1.0f;
	pVtx[3].rhw = 1.0f;

	// 頂点カラー設定
	pVtx[0].col = m_col;
	pVtx[1].col = m_col;
	pVtx[2].col = m_col;
	pVtx[3].col = m_col;

	// テクスチャ座標設定
	pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
	pVtx[1].tex = D3DXVECTOR2(1.0f / (float)nNumUAnim, 0.0f);
	pVtx[2].tex = D3DXVECTOR2(0.0f, 1.0f / (float)nNumVAnim);
	pVtx[3].tex = D3DXVECTOR2(1.0f / (float)nNumUAnim, 1.0f / (float)nNumVAnim);

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();

	// 初期化結果を返す
	return hr;
}

//==================================================================================
// --- 初期化処理 (位置と角度指定) ---
//==================================================================================
HRESULT CObject2DAnim::Init(const D3DXVECTOR3 &pos, const D3DXVECTOR3 &rot, const int nNumUAnim, const int nNumVAnim)
{
	HRESULT hr;					// テクスチャ読み込みの判定
	VERTEX_2D* pVtx = NULL;		// 頂点情報へのポインタ
	CRenderer* pRenderer = CManager::GetInstance()->GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ

	// 各変数の初期化
	m_col = INIT_COLOR;					// 色
	m_size = D3DXVECTOR2(INIT_WIDTH, INIT_HEIGHT);		// サイズ

	// 引数を保存
	m_pos = pos;		// 位置
	m_rot = rot;		// 角度
	m_nNumUAnim = nNumUAnim;			// U座標のアニメーション数 
	m_nNumVAnim = nNumVAnim;			// V座標のアニメーション数
	m_uvSize = D3DXVECTOR2(1.0f / (float)nNumUAnim, 1.0f / (float)nNumVAnim);	// テクスチャのサイズ

	// 頂点バッファ作成
	hr = pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&m_pVtxBuff,
		NULL);

	if (FAILED(hr))
	{ // 頂点バッファの生成に失敗した場合、エラーを返す
		return hr;
	}

	// 対角線の長さと角度を求める
	m_fLength = sqrtf(powf(INIT_WIDTH, 2) + powf(INIT_HEIGHT, 2)) * 0.5f;
	m_fAngle = atan2f(INIT_WIDTH, INIT_HEIGHT);

	// 頂点バッファをロック
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	pVtx[0].pos.x = m_pos.x + sinf(D3DX_PI + m_fAngle + m_rot.y) * m_fLength;
	pVtx[0].pos.y = m_pos.y + cosf(D3DX_PI + m_fAngle + m_rot.y) * m_fLength;
	pVtx[0].pos.z = 0.0f;

	pVtx[1].pos.x = m_pos.x + sinf(D3DX_PI - m_fAngle + m_rot.y) * m_fLength;
	pVtx[1].pos.y = m_pos.y + cosf(D3DX_PI - m_fAngle + m_rot.y) * m_fLength;
	pVtx[1].pos.z = 0.0f;

	pVtx[2].pos.x = m_pos.x + sinf(-m_fAngle + m_rot.y) * m_fLength;
	pVtx[2].pos.y = m_pos.y + cosf(-m_fAngle + m_rot.y) * m_fLength;
	pVtx[2].pos.z = 0.0f;

	pVtx[3].pos.x = m_pos.x + sinf(m_fAngle + m_rot.y) * m_fLength;
	pVtx[3].pos.y = m_pos.y + cosf(m_fAngle + m_rot.y) * m_fLength;
	pVtx[3].pos.z = 0.0f;

	// 座標変換用変数設定
	pVtx[0].rhw = 1.0f;
	pVtx[1].rhw = 1.0f;
	pVtx[2].rhw = 1.0f;
	pVtx[3].rhw = 1.0f;

	// 頂点カラー設定
	pVtx[0].col = m_col;
	pVtx[1].col = m_col;
	pVtx[2].col = m_col;
	pVtx[3].col = m_col;

	// テクスチャ座標設定
	pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
	pVtx[1].tex = D3DXVECTOR2(1.0f / (float)nNumUAnim, 0.0f);
	pVtx[2].tex = D3DXVECTOR2(0.0f, 1.0f / (float)nNumVAnim);
	pVtx[3].tex = D3DXVECTOR2(1.0f / (float)nNumUAnim, 1.0f / (float)nNumVAnim);

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();

	// 初期化結果を返す
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CObject2DAnim::Uninit(void)
{
	// 頂点バッファの破棄
	if (m_pVtxBuff)
	{ // 確保されていれば解放する
		m_pVtxBuff->Release();
		m_pVtxBuff = NULL;
	}

	// 自分自身を破棄
	CObject::Release();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CObject2DAnim::Update(void)
{
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CObject2DAnim::Draw(void)
{
	CRenderer *pRenderer = CManager::GetInstance()->GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ

	// 頂点バッファをストリームに設定
	pDevice->SetStreamSource(0, m_pVtxBuff, 0, sizeof(VERTEX_2D));

	// テクスチャ設定
	pDevice->SetTexture(0, m_pTexture);

	// 頂点フォーマット設定
	pDevice->SetFVF(FVF_VERTEX_2D);

	// ポリゴンの描画
	pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP,
		0,
		2);
}

//==================================================================================
// --- 位置設定処理 ---
//==================================================================================
void CObject2DAnim::SetPosition(const D3DXVECTOR3 &position)
{
	VERTEX_2D *pVtx = NULL;		// 頂点情報へのポインタ

	// 位置を保存
	m_pos = position;

	// 頂点バッファをロック
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// 頂点座標設定
	pVtx[0].pos.x = m_pos.x + sinf(D3DX_PI + m_fAngle + m_rot.y) * m_fLength;
	pVtx[0].pos.y = m_pos.y + cosf(D3DX_PI + m_fAngle + m_rot.y) * m_fLength;
	pVtx[0].pos.z = 0.0f;

	pVtx[1].pos.x = m_pos.x + sinf(D3DX_PI - m_fAngle + m_rot.y) * m_fLength;
	pVtx[1].pos.y = m_pos.y + cosf(D3DX_PI - m_fAngle + m_rot.y) * m_fLength;
	pVtx[1].pos.z = 0.0f;

	pVtx[2].pos.x = m_pos.x + sinf(-m_fAngle + m_rot.y) * m_fLength;
	pVtx[2].pos.y = m_pos.y + cosf(-m_fAngle + m_rot.y) * m_fLength;
	pVtx[2].pos.z = 0.0f;

	pVtx[3].pos.x = m_pos.x + sinf(m_fAngle + m_rot.y) * m_fLength;
	pVtx[3].pos.y = m_pos.y + cosf(m_fAngle + m_rot.y) * m_fLength;
	pVtx[3].pos.z = 0.0f;

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();
}

//==================================================================================
// --- 角度設定処理 ---
//==================================================================================
void CObject2DAnim::SetRotation(const D3DXVECTOR3 &rotation)
{
	VERTEX_2D *pVtx = NULL;		// 頂点情報へのポインタ

	// 角度を保存
	m_rot = rotation;

	// 頂点バッファをロック
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// 頂点座標設定
	pVtx[0].pos.x = m_pos.x + sinf(D3DX_PI + m_fAngle + m_rot.y) * m_fLength;
	pVtx[0].pos.y = m_pos.y + cosf(D3DX_PI + m_fAngle + m_rot.y) * m_fLength;
	pVtx[0].pos.z = 0.0f;

	pVtx[1].pos.x = m_pos.x + sinf(D3DX_PI - m_fAngle + m_rot.y) * m_fLength;
	pVtx[1].pos.y = m_pos.y + cosf(D3DX_PI - m_fAngle + m_rot.y) * m_fLength;
	pVtx[1].pos.z = 0.0f;

	pVtx[2].pos.x = m_pos.x + sinf(-m_fAngle + m_rot.y) * m_fLength;
	pVtx[2].pos.y = m_pos.y + cosf(-m_fAngle + m_rot.y) * m_fLength;
	pVtx[2].pos.z = 0.0f;

	pVtx[3].pos.x = m_pos.x + sinf(m_fAngle + m_rot.y) * m_fLength;
	pVtx[3].pos.y = m_pos.y + cosf(m_fAngle + m_rot.y) * m_fLength;
	pVtx[3].pos.z = 0.0f;

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();
}

//==================================================================================
// --- 位置+角度の設定処理 ---
//==================================================================================
void CObject2DAnim::SetPositionAndRotation(const D3DXVECTOR3 &position, const D3DXVECTOR3 &rotation)
{
	VERTEX_2D* pVtx = NULL;		// 頂点情報へのポインタ

	// 位置+角度を保存
	m_pos = position;
	m_rot = rotation;

	// 頂点バッファをロック
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// 頂点座標設定
	pVtx[0].pos.x = m_pos.x + sinf(D3DX_PI + m_fAngle + m_rot.y) * m_fLength;
	pVtx[0].pos.y = m_pos.y + cosf(D3DX_PI + m_fAngle + m_rot.y) * m_fLength;
	pVtx[0].pos.z = 0.0f;

	pVtx[1].pos.x = m_pos.x + sinf(D3DX_PI - m_fAngle + m_rot.y) * m_fLength;
	pVtx[1].pos.y = m_pos.y + cosf(D3DX_PI - m_fAngle + m_rot.y) * m_fLength;
	pVtx[1].pos.z = 0.0f;

	pVtx[2].pos.x = m_pos.x + sinf(-m_fAngle + m_rot.y) * m_fLength;
	pVtx[2].pos.y = m_pos.y + cosf(-m_fAngle + m_rot.y) * m_fLength;
	pVtx[2].pos.z = 0.0f;

	pVtx[3].pos.x = m_pos.x + sinf(m_fAngle + m_rot.y) * m_fLength;
	pVtx[3].pos.y = m_pos.y + cosf(m_fAngle + m_rot.y) * m_fLength;
	pVtx[3].pos.z = 0.0f;

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();
}

//==================================================================================
// --- サイズ設定処理 ---
//==================================================================================
void CObject2DAnim::SetSize(const D3DXVECTOR2 &size)
{
	VERTEX_2D *pVtx = NULL;		// 頂点情報へのポインタ

	// サイズを保存
	m_size = size;

	// 対角線の長さと角度を求める
	m_fLength = sqrtf(powf(size.x, 2) + powf(size.y, 2)) * 0.5f;
	m_fAngle = atan2f(size.x, size.y);

	// 頂点バッファをロック
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// 頂点座標設定
	pVtx[0].pos.x = m_pos.x + sinf(D3DX_PI + m_fAngle + m_rot.y) * m_fLength;
	pVtx[0].pos.y = m_pos.y + cosf(D3DX_PI + m_fAngle + m_rot.y) * m_fLength;
	pVtx[0].pos.z = 0.0f;

	pVtx[1].pos.x = m_pos.x + sinf(D3DX_PI - m_fAngle + m_rot.y) * m_fLength;
	pVtx[1].pos.y = m_pos.y + cosf(D3DX_PI - m_fAngle + m_rot.y) * m_fLength;
	pVtx[1].pos.z = 0.0f;

	pVtx[2].pos.x = m_pos.x + sinf(-m_fAngle + m_rot.y) * m_fLength;
	pVtx[2].pos.y = m_pos.y + cosf(-m_fAngle + m_rot.y) * m_fLength;
	pVtx[2].pos.z = 0.0f;

	pVtx[3].pos.x = m_pos.x + sinf(m_fAngle + m_rot.y) * m_fLength;
	pVtx[3].pos.y = m_pos.y + cosf(m_fAngle + m_rot.y) * m_fLength;
	pVtx[3].pos.z = 0.0f;

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();
}

//==================================================================================
// --- 色設定処理 ---
//==================================================================================
void CObject2DAnim::SetColor(const D3DXCOLOR &col)
{
	VERTEX_2D *pVtx = NULL;		// 頂点情報へのポインタ

	// 色を保存
	m_col = col;

	// 頂点バッファをロック
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// 頂点カラー設定
	pVtx[0].col = m_col;
	pVtx[1].col = m_col;
	pVtx[2].col = m_col;
	pVtx[3].col = m_col;
	
	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();
}

//==================================================================================
// --- U座標のアニメーション数設定処理 ---
//==================================================================================
void CObject2DAnim::SetNumUAnim(const int nNumUAnim)
{
	VERTEX_2D *pVtx = NULL;		// 頂点情報へのポインタ

	// アニメーション数を保存して、UVサイズを変更
	m_nNumUAnim = nNumUAnim;
	m_uvSize.x = 1.0f / (float)nNumUAnim;

	// 頂点バッファをロック
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// UV座標のカウント
	int nUCount = m_nPatternAnim % m_nNumUAnim;		// U座標のテクスチャカウント
	int nVCount = m_nPatternAnim / m_nNumVAnim;		// V座標のテクスチャカウント

	// テクスチャ座標設定
	pVtx[0].tex = D3DXVECTOR2(nUCount * m_uvSize.x, nVCount * m_uvSize.y);
	pVtx[1].tex = D3DXVECTOR2(nUCount * m_uvSize.x + m_uvSize.x, nVCount * m_uvSize.y);
	pVtx[2].tex = D3DXVECTOR2(nUCount * m_uvSize.x, nVCount * m_uvSize.y + m_uvSize.y);
	pVtx[3].tex = D3DXVECTOR2(nUCount * m_uvSize.x + m_uvSize.x, nVCount * m_uvSize.y + m_uvSize.y);

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();
}

//==================================================================================
// --- U座標のアニメーション数設定処理 ---
//==================================================================================
void CObject2DAnim::SetNumVAnim(const int nNumVAnim)
{
	VERTEX_2D *pVtx = NULL;		// 頂点情報へのポインタ

	// アニメーション数を保存して、UVサイズを変更
	m_nNumVAnim = nNumVAnim;
	m_uvSize.y = 1.0f / (float)nNumVAnim;

	// 頂点バッファをロック
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// UV座標のカウント
	int nUCount = m_nPatternAnim % m_nNumUAnim;		// U座標のテクスチャカウント
	int nVCount = m_nPatternAnim / m_nNumVAnim;		// V座標のテクスチャカウント

	// テクスチャ座標設定
	pVtx[0].tex = D3DXVECTOR2(nUCount * m_uvSize.x, nVCount * m_uvSize.y);
	pVtx[1].tex = D3DXVECTOR2(nUCount * m_uvSize.x + m_uvSize.x, nVCount * m_uvSize.y);
	pVtx[2].tex = D3DXVECTOR2(nUCount * m_uvSize.x, nVCount * m_uvSize.y + m_uvSize.y);
	pVtx[3].tex = D3DXVECTOR2(nUCount * m_uvSize.x + m_uvSize.x, nVCount * m_uvSize.y + m_uvSize.y);

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();
}

//==================================================================================
// --- U座標のアニメーション数設定処理 ---
//==================================================================================
void CObject2DAnim::SetNumUVAnim(const int nNumUAnim, const int nNumVAnim)
{
	VERTEX_2D *pVtx = NULL;		// 頂点情報へのポインタ

	// アニメーション数を保存して、UVサイズを変更
	m_nNumUAnim = nNumUAnim;
	m_nNumVAnim = nNumVAnim;
	m_uvSize.x = 1.0f / (float)nNumUAnim;
	m_uvSize.y = 1.0f / (float)nNumVAnim;

	// 頂点バッファをロック
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// UV座標のカウント
	int nUCount = m_nPatternAnim % m_nNumUAnim;		// U座標のテクスチャカウント
	int nVCount = m_nPatternAnim / m_nNumVAnim;		// V座標のテクスチャカウント

	// テクスチャ座標設定
	pVtx[0].tex = D3DXVECTOR2(nUCount * m_uvSize.x, nVCount * m_uvSize.y);
	pVtx[1].tex = D3DXVECTOR2(nUCount * m_uvSize.x + m_uvSize.x, nVCount * m_uvSize.y);
	pVtx[2].tex = D3DXVECTOR2(nUCount * m_uvSize.x, nVCount * m_uvSize.y + m_uvSize.y);
	pVtx[3].tex = D3DXVECTOR2(nUCount * m_uvSize.x + m_uvSize.x, nVCount * m_uvSize.y + m_uvSize.y);

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();
}

//==================================================================================
// --- U座標のアニメーション数設定処理 ---
//==================================================================================
void CObject2DAnim::SetPatternAnim(const int nPatternAnim)
{
	VERTEX_2D *pVtx = NULL;		// 頂点情報へのポインタ

	// アニメーションNoを保存
	m_nPatternAnim = nPatternAnim;

	// 頂点バッファをロック
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// UV座標のカウント
	int nUCount = m_nPatternAnim % m_nNumUAnim;		// U座標のテクスチャカウント
	int nVCount = m_nPatternAnim / m_nNumVAnim;		// V座標のテクスチャカウント

	// テクスチャ座標設定
	pVtx[0].tex = D3DXVECTOR2(nUCount * m_uvSize.x, nVCount * m_uvSize.y);
	pVtx[1].tex = D3DXVECTOR2(nUCount * m_uvSize.x + m_uvSize.x, nVCount * m_uvSize.y);
	pVtx[2].tex = D3DXVECTOR2(nUCount * m_uvSize.x, nVCount * m_uvSize.y + m_uvSize.y);
	pVtx[3].tex = D3DXVECTOR2(nUCount * m_uvSize.x + m_uvSize.x, nVCount * m_uvSize.y + m_uvSize.y);

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();
}