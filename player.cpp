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
#include "player.h"
#include "manager.h"
#include "renderer.h"
#include "input.h"
#include "sound.h"
#include "bullet.h"
#include "particle.h"
#include "meshOrbit2D.h"
#include "vec2math.h"
#include "vec3math.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define INIT_WIDTH		(50)		// 初期の幅
#define INIT_HEIGHT		(50)		// 初期の高さ
#define MOVE_ACCELE		(0.75f)		// 加速度
#define MOVEROT_ACCELE	(0.005f)	// 回転加速度
#define MOVE_RESIST		(0.03f)		// 加速度の減速係数
#define SHOT_LENGTH		(30.0f)		// 弾が発射される為のマウスとの最低距離
#define SHOT_INTERVAL	(10)		// プレイヤーが弾を残す間隔
#define BULLET_LIFE		(60)		// 発射した弾の寿命
#define BLINK_INTERVAL	(10)		// 点滅する間隔
#define DEATH_COLOR		(D3DXCOLOR(1.0f, 0.0f, 0.0f, 0.5f))	// 死亡時の色
#define TEX_PATH		"data/TEXTURE/player.png"			// プレイヤーのテクスチャ
#define SPAWN_POSITION	(D3DXVECTOR3(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f, 0.0f))		// プレイヤーの出現位置

//**********************************************************************************
// *** 静的メンバ変数 ***
//**********************************************************************************
LPDIRECT3DTEXTURE9 CPlayer::m_pTexture = nullptr;			// 共有テクスチャ
int CPlayer::m_aStateCount[STATE_MAX] =						// 各状態の初期カウント
{
	0,		// 無し
	0,		// 通常時
	60,		// 出現時
	0		// 死亡時
};

//==================================================================================
// --- テクスチャの読み込み処理 ---
//==================================================================================
HRESULT CPlayer::Load(void)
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
void CPlayer::Unload(void)
{
	// テクスチャの破棄
	if (m_pTexture != nullptr)
	{ // テクスチャが読み込まれていれば
		m_pTexture->Release();
		m_pTexture = nullptr;
	}
}

//==================================================================================
// --- プレイヤーの生成処理 ---
//==================================================================================
CPlayer *CPlayer::Create(const D3DXVECTOR3 &pos)
{
	CPlayer *pPlayer = NULL;		// 生成したオブジェクトへのポインタ

	if (CObject::GetNumAll() >= MAX_OBJECT)
	{ // オブジェクトの総数が配列の最大数だった場合
		// 生成せずにNULLを返す
		return NULL;
	}

	// オブジェクトの生成
	pPlayer = new CPlayer;
	if (pPlayer == NULL)
	{ // 生成に失敗した場合、NULLを返す
		return NULL;
	}

	// 初期化処理
	pPlayer->Init(pos);

	// テクスチャ割り当て
	pPlayer->BindTexture(m_pTexture);

	return pPlayer;
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CPlayer::CPlayer(const int nPriority) : CObject2D(nPriority)
{
	// メンバ変数をクリア
	m_move = VECTOR3_NULL;
	m_distRot = VECTOR3_NULL;
	m_nCounterShot = 0;
	m_nCounterShot = 0;
	m_state = STATE_NONE;

	// タイプを指定
	SetType(TYPE_PLAYER);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CPlayer::~CPlayer()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CPlayer::Init(const D3DXVECTOR3 &pos)
{
	HRESULT hr = S_OK;	// 関数の結果
	CManager* pManager = CManager::GetInstance();		// マネージャへのポインタ

	// 親クラスの初期化
	hr = CObject2D::Init(pos, D3DXVECTOR2(INIT_WIDTH, INIT_HEIGHT));
	CObject2D::SetOffset(pManager->GetOffset());

	m_pOrbit2D = CMeshOrbit2D::Create(pos, CObject2D::GetRotation(), 30, 50.0f);

	// 初期化結果を返す
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CPlayer::Uninit(void)
{
	// 親クラスの終了処理を呼ぶ
	CObject2D::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CPlayer::Update(void)
{
	CManager *pManager = CManager::GetInstance();		// マネージャへのポインタ
	CInputMouse *pMouse = pManager->GetInputMouse();	// マウスへのポインタ
	auto *pSound = pManager->GetSound();				// サウンドへのポインタ
	D3DXVECTOR3 pos = CObject2D::GetPosition();			// プレイヤーの位置
	D3DXVECTOR3 rot = CObject2D::GetRotation();			// プレイヤーの角度
	D3DXCOLOR col = CObject2D::GetColor();				// プレイヤーの色
	D3DXVECTOR3 offset = pManager->GetOffset();			// オフセット

	if (pManager->GetEnd() == true || pManager->GetStart() == false)
	{ // ゲームが終了している場合、更新をストップ
		return;
	}

	// ステートによって処理分岐
	switch (m_state)
	{
	// 何もなし
	case STATE_NONE:

		break;

	// 通常
	case STATE_NORMAL:

		break;

	// 出現時
	case STATE_APPEAR:

		// 状態カウンターを減少
		m_nCounterState--;
		if (m_nCounterState > 0)
		{ // 出現状態なら点滅
			if (m_nCounterState % (BLINK_INTERVAL * 2) < BLINK_INTERVAL)
			{ // 不可視状態
				CObject2D::SetDisp(false);
			}
			else
			{ // 可視状態
				CObject2D::SetDisp(true);
			}
		}
		else
		{ // 一定時間経過後、通常状態へ戻す
			CObject2D::SetDisp(true);
			SetState(STATE_NORMAL);
		}

		break;

	// 死亡時
	case STATE_DEATH:

		if (col != DEATH_COLOR)
		{ // 死亡時の色ではなかった場合、色を変更
			col = DEATH_COLOR;
			CObject2D::SetColor(col);
		}

		// 後続処理をスキップ
		return;

	default:
		break;
	}

	// 位置と角度の更新
	pos += m_move;
	rot += (m_distRot - rot) * MOVE_ACCELE;

	// オービットの位置設定
	m_pOrbit2D->SetRotation(rot);
	m_pOrbit2D->SetPosition(pos);

	// マウス入力の処理
	if (pMouse->GetPress(CInputMouse::KEY_LEFT))
	{ // マウスの左ボタンが押されていれば
		D3DXVECTOR3 mousePos;		// マウス座標
		D3DXVECTOR3 angle;			// マウスとプレイヤーの方向ベクトル
		float fAngle;				// マウスとプレイヤーの角度
		float fLength;				// マウスとプレイヤーの距離

		// ウィンドウ座標取得
		mousePos = pMouse->GetPositionInClient();
		mousePos -= offset;

		// マウスとプレイヤーの角度を求める
		angle = Vec3::Direction(mousePos, pos);
		fAngle = Vec2::Direction(Vec3::ToVector2(mousePos), Vec3::ToVector2(pos));

		// マウスとプレイヤーの距離を求める
		fLength = Vec3::Length(mousePos, pos);

		// 加速度を更新
		m_move += angle * MOVE_ACCELE;

		// 目標角度を更新
		m_distRot.y = fAngle;

		// 追尾音再生
		if (pSound->GetPlay(CSound::LABEL_SE_HOMING) == false)
		{
			pSound->Play(CSound::LABEL_SE_HOMING);
		}

		if (fLength > SHOT_LENGTH)
		{ // マウスと一定距離離れていれば
			// 発射カウントを進める
			m_nCounterShot++;
			if (m_nCounterShot % SHOT_INTERVAL == 0)
			{ // カウントが一定時間経ったとき、弾を残す
				auto type = CBullet::TYPE_GORAKU;		// 弾の種類

				CBullet::Create(type, pos, BULLET_LIFE);

				// 発射音再生
				pSound->Play(CSound::LABEL_SE_SPAWN_BULLET);
			}
		}
	}

	if (!Vec2::IsInScreen(Vec3::ToVector2(pos)))
	{ // スクリーン外にいるなら、位置を強制
		if (pos.x < 0.0f - offset.x || pos.x > SCREEN_WIDTH - offset.x)
		{
			pos.x = (pos.x < 0.0f - offset.x) ? 0.0f - offset.x : SCREEN_WIDTH - offset.x;
		}

		if (pos.y < 0.0f || pos.y > SCREEN_HEIGHT)
		{
			pos.y = (pos.y < 0.0f) ? 0.0f : SCREEN_HEIGHT;
		}
	}

	// 位置と角度を適用
	CObject2D::SetPositionAndRotation(pos, rot);
	CObject2D::SetOffset(offset);

	// 移動量の更新
	m_move.x += (0.0f - m_move.x) * MOVE_RESIST;
	m_move.y += (0.0f - m_move.y) * MOVE_RESIST;
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CPlayer::Draw(void)
{
	// 親クラスの描画処理を呼ぶ
	CObject2D::Draw();
}

//==================================================================================
// --- ステート設定処理 ---
//==================================================================================
void CPlayer::SetState(const STATE state)
{
	CParticle *pParticle = nullptr;		// パーティクルへのポインタ

	// ステートを保存
	m_state = state;

	// 状態カウンターを変更
	m_nCounterState = m_aStateCount[state];

	// 各ステートの即時処理
	switch (m_state)
	{
	// 何もなし
	case STATE_NONE:

		break;

	// 通常
	case STATE_NORMAL:

		break;

	// 出現時
	case STATE_APPEAR:
		// 出現位置をリセット
		CObject2D::SetPosition(SPAWN_POSITION);
		break;

	// 死亡時
	case STATE_DEATH:

		// パーティクル生成
		pParticle = CParticle::Create(CObject2D::GetPosition(), 5, 25.0f, 150);
		if (pParticle != nullptr)
		{ // パーティクル生成に成功していれば色変更
			pParticle->SetColor(DEATH_COLOR);
		}

		break;

	default:
		break;
	}
}