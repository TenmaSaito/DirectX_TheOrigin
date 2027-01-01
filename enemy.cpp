//==================================================================================
// 
// 敵クラスのソースファイル [enemy.cpp]
// Author : TENMA SAITO
// Date   : 2026/5/18
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "enemy.h"
#include "manager.h"
#include "renderer.h"
#include "debugproc.h"
#include "vec2math.h"
#include "vec3math.h"
#include "player.h"
#include "result.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define INIT_WIDTH		(100)		// 初期の幅
#define INIT_HEIGHT		(100)		// 初期の高さ
#define MOVEROT_ACCELE	(0.005f)	// 回転加速度
#define SPD_INCREASE	(1.01f)		// 速度の加速係数
#define SPD_MAX			(0.08f)		// 速度の最大値
#define PARTICLE_COLOR	(D3DXCOLOR(1.0f, 0.0f, 0.0f, 1.0f))		// プレイヤーと当たった時のパーティクルの色
#define TEX_PATH		"data/TEXTURE/enemy000.png"				// 敵のテクスチャ

//**********************************************************************************
// *** 静的メンバ変数 ***
//**********************************************************************************
LPDIRECT3DTEXTURE9 CEnemy::m_apTexture[TYPE_MAX] = {};			// 共有テクスチャ
const char *CEnemy::m_apTexturePath[TYPE_MAX] =
{
	"data/TEXTURE/working.png",		// 労働テクスチャ
	"data/TEXTURE/studying.png",	// 勉学テクスチャ
	"data/TEXTURE/exam.png",		// 試験テクスチャ
	"data/TEXTURE/real.png",		// 現実テクスチャ
};

//==================================================================================
// --- テクスチャの読み込み処理 ---
//==================================================================================
HRESULT CEnemy::Load(void)
{
	HRESULT hr = S_OK;		// 処理結果
	CRenderer* pRenderer = CManager::GetInstance()->GetRenderer();			// レンダラーへのポインタ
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
void CEnemy::Unload(void)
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
// --- 生成処理 ---
//==================================================================================
CEnemy *CEnemy::Create(const D3DXVECTOR3 &pos)
{
	CEnemy *pPlayer = NULL;		// 生成したオブジェクトへのポインタ

	if (CObject::GetNumAll() >= MAX_OBJECT)
	{ // オブジェクトの総数が配列の最大数だった場合
		// 生成せずにNULLを返す
		return NULL;
	}

	// オブジェクトの生成
	pPlayer = new CEnemy;
	if (pPlayer == NULL)
	{ // 生成に失敗した場合、NULLを返す
		return NULL;
	}

	// 初期化処理
	pPlayer->Init(pos);

	// タイプを指定
	pPlayer->SetType(TYPE_ENEMY);

	// テクスチャ割り当て
	pPlayer->BindTexture(m_apTexture[0]);

	return pPlayer;
}

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CEnemy *CEnemy::Create(const D3DXVECTOR3 &pos, const D3DXVECTOR3 &rot, const float fSpeed, const TYPE type)
{
	CEnemy *pEnemy = NULL;		// 生成したオブジェクトへのポインタ

	if (CObject::GetNumAll() >= MAX_OBJECT)
	{ // オブジェクトの総数が配列の最大数だった場合
		// 生成せずにNULLを返す
		return NULL;
	}

	// オブジェクトの生成
	pEnemy = new CEnemy;
	if (pEnemy == NULL)
	{ // 生成に失敗した場合、NULLを返す
		return NULL;
	}

	// 初期化処理
	pEnemy->Init(pos, rot, fSpeed);

	// テクスチャ割り当て
	pEnemy->BindTexture(m_apTexture[type]);

	return pEnemy;
}

//==================================================================================
// --- ランダムなタイプ取得処理 ---
//==================================================================================
CEnemy::TYPE CEnemy::GetRandomType(void)
{
	int nType = rand() % CEnemy::TYPE_MAX;		// タイプ
	return static_cast<TYPE>(nType);
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CEnemy::CEnemy(const int nPriority) : CObject2D(nPriority)
{
	// メンバ変数をクリア
	m_move = VECTOR3_NULL;
	m_moveRot = VECTOR3_NULL;
	m_fSpeed = 0.0f;

	// タイプを指定
	SetType(TYPE_ENEMY);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CEnemy::~CEnemy()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CEnemy::Init(void)
{
	HRESULT hr = S_OK;	// 関数の結果

	// 親クラスの初期化
	hr = CObject2D::Init();

	// 初期化結果を返す
	return hr;
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CEnemy::Init(const D3DXVECTOR3 &pos)
{
	HRESULT hr = S_OK;	// 関数の結果

	// 親クラスの初期化
	hr = CObject2D::Init(pos);

	// 初期化結果を返す
	return hr;
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CEnemy::Init(const D3DXVECTOR3 &pos, const D3DXVECTOR3 &rot, const float fSpeed)
{
	HRESULT hr = S_OK;	// 関数の結果

	// 親クラスの初期化
	hr = CObject2D::Init(pos);

	// 速度を保存
	m_fSpeed = fSpeed;

	// 初期化結果を返す
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CEnemy::Uninit(void)
{
	// 親クラスの終了処理を呼ぶ
	CObject2D::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CEnemy::Update(void)
{
	D3DXVECTOR3 pos = CObject2D::GetPosition();			// 敵の位置
	D3DXVECTOR3 rot = CObject2D::GetRotation();			// 敵の角度
	CManager *pManager = CManager::GetInstance();		// マネージャへのポインタ
	CDebugProc *pDbgProc = pManager->GetDebugProc();	// デバッグプロシージャへのポインタ
	CPlayer *pPlayer = pManager->GetPlayer();			// プレイヤーへのポインタ
	auto statePlayer = pPlayer->GetState();				// プレイヤーの状態
	D3DXVECTOR3 angle;		// 自身とプレイヤーの角度

	if (pManager->GetEnd() == true)
	{ // ゲームが終わっていれば更新しない
		return;
	}

	// マウスとプレイヤーの角度を求める
	angle = Vec3::Direction(pPlayer->GetPosition(), pos);

	// 加速度を更新
	m_move += angle * m_fSpeed;

	// 速度をアップ
	m_fSpeed *= SPD_INCREASE;
	if (m_fSpeed >= SPD_MAX)
	{ // 速度を制限
		m_fSpeed = SPD_MAX;
	}

	// 位置と角度の更新
	pos.x += m_move.x;
	pos.y += m_move.y;
	rot += m_moveRot;

	// 位置と角度を適用
	CObject2D::SetPositionAndRotation(pos, rot);
	CObject2D::SetOffset(pManager->GetOffset());

	// プレイヤーとの当たり判定
	if (CollsionPlayer(pos) == true && pPlayer->GetState() == CPlayer::STATE_NORMAL)
	{ // 当たった場合
		// プレイヤーを死亡状態に設定
		pPlayer->SetState(CPlayer::STATE_DEATH);

		if (pManager->GetEnd() == false)
		{
			pManager->SetEnd(true);
			CResult::Create(CResult::RESULT_GAMEOVER);
		}
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CEnemy::Draw(void)
{
	// 親クラスの描画処理を呼ぶ
	CObject2D::Draw();
}

//==================================================================================
// --- プレイヤーとの当たり判定処理 ---
//==================================================================================
bool CEnemy::CollsionPlayer(const D3DXVECTOR3 &pos)
{
	CPlayer *pPlayer = nullptr;	// プレイヤーへのポインタ

	// プレイヤーを取得
	pPlayer = CManager::GetInstance()->GetPlayer();

	if (pPlayer != NULL)
	{ // NULLではなかった場合
		D3DXVECTOR3 posPlayer;	// プレイヤーの位置
		float fLengthPlayer;	// プレイヤーの半径
		float fLength;			// 弾の半径

		// プレイヤーの位置を取得
		posPlayer = pPlayer->GetPosition();

		// プレイヤーの対角線の長さを取得
		fLengthPlayer = pPlayer->GetLength();

		// 自身の対角線の長さを取得
		fLength = CObject2D::GetLength();
		if (Vec3::Length(pos, posPlayer) <= (fLengthPlayer + fLength))
		{ // 対角線の長さの合計よりも近くにいた場合、判定成功
			return true;
		}
	}

	// 当たっていない
	return false;
}