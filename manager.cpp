//==================================================================================
// 
// マネージャクラスのソースファイル [manager.cpp]
// Author : TENMA SAITO
// Date   : 2026/5/12
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "manager.h"
#include "renderer.h"
#include "input.h"
#include "joypad.h"
#include "debugproc.h"
#include "sound.h"
#include "texture.h"
#include "object.h"
#include "object2D.h"
#include "number.h"
#include "player.h"
#include "bullet.h"
#include "explosion.h"
#include "enemy.h"
#include "score.h"
#include "timer.h"
#include "effect.h"
#include "escape.h"
#include "bg.h"
#include "prepare.h"
#include "result.h"
#include "goal.h"
#include "startbutton.h"
#include "meshOrbit2D.h"
#include "rand.h"
#include "vec3math.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define PLAYER_POS		Constant::Middle	// プレイヤーの初期位置
#define MAX_GENERATE_FRAME		(120)		// 次の敵が出現するまでの最小間隔
#define MIN_GENERATE_FRAME		(240)		// 次の敵が出現するまでの最大間隔
#define MAX_GENERATE_NUM		(1)			// 出現する敵の総数の最小
#define MIN_GENERATE_NUM		(3)			// 出現する敵の総数の最大
#define MAX_SPEED_ENEMY			(0.03f)		// 敵の最大速度
#define MIN_SPEED_ENEMY			(0.01f)		// 敵の最小速度
#define MAX_RADIUS_ENEMY		(170.0f)	// 敵の最大サイズ
#define MIN_RADIUS_ENEMY		(80.0f)		// 敵の最小サイズ
#define GAME_TIMER				(60)		// 制限時間
#define GOAL_OFFSET				(5000.0f)	// ゴールのX軸のずれ
#define GOAL_SIZE				(D3DXVECTOR2(250.0f, 250.0f))	// ゴールのサイズ
#define FIRST_SLIDE_SPD			(0.007f)	// ゴールからスタート位置への移動スピード
#define SECOND_SLIDE_SPD		(0.0004f)	// スタートからゴール位置への移動スピード
#define WAIT_COUNT				(120)		// ゴールでの移動待機時間
#define SB_BLINK_BEFORE			(60)		// スタートボタンの最初の点滅間隔
#define SB_BLINK_AFTER			(2)			// スタートボタンのクリック時の点滅間隔
#define END_BLINK_NUM			(15)		// 点滅の回数

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CManager::CManager()
{
	// 各メンバ変数のクリア
	m_hWnd = nullptr;
	m_pRenderer = nullptr;
	m_pInputKeyboard = nullptr;
	m_pInputMouse = nullptr;
	m_pJoypad = nullptr;
	m_pDebugProc = nullptr;
	m_pPlayer = nullptr;
	m_pBg = nullptr;
	m_pSound = nullptr;
	m_pScore = nullptr;
	m_pPrepare = nullptr;
	m_pGoal = nullptr;
	m_pStartButton = nullptr;
	m_pTexture = nullptr;
	m_nCountFPS = 0;
	m_nCounterFrame = 0;
	m_nWaitCount = 0;
	m_offset = VECTOR3_NULL;
	m_currentOffset = VECTOR3_NULL;
	m_fSeconds = 0.0f;
	m_bEnd = false;
	m_bStart = false;
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CManager::~CManager()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CManager::Init(const HINSTANCE hInstance, const HWND hWnd, const BOOL bWindow)
{
	HRESULT hr = S_OK;		// 各関数の結果

	if (hWnd == nullptr)
	{ // ウィンドウハンドルがNULLの場合、失敗
		return E_FAIL;
	}

	// ウィンドウハンドルを保存
	m_hWnd = hWnd;

	// レンダラーの生成
	if (m_pRenderer == nullptr)
	{ // レンダラーがNULLの場合
		// レンダラーを生成
		m_pRenderer = new CRenderer;
		if (m_pRenderer == nullptr)
		{ // 生成失敗
			MessageBox(hWnd, "レンダラーの生成に失敗しました！", "Failed", MB_ICONERROR);
			return E_FAIL;
		}

		// レンダラーの初期化
		hr = m_pRenderer->Init(hWnd, bWindow);
		if (FAILED(hr))
		{ // レンダラーの初期化失敗
			MessageBox(hWnd, "レンダラーの初期化に失敗しました！", "Failed", MB_ICONERROR);
			return E_FAIL;
		}
	}

	// キーボードの生成
	if (m_pInputKeyboard == nullptr)
	{ // もしまだ生成されていないなら
		// キーボードを生成
		m_pInputKeyboard = new CInputKeyboard;
		if (m_pInputKeyboard == nullptr)
		{ // 生成失敗
			MessageBox(hWnd, "キーボードの生成に失敗しました！", "Failed", MB_ICONERROR);
			return E_FAIL;
		}

		// キーボードの初期化
		hr = m_pInputKeyboard->Init(hInstance, hWnd);
		if (FAILED(hr))
		{ // キーボードの初期化失敗
			MessageBox(hWnd, "キーボードの初期化に失敗しました！", "Failed", MB_ICONERROR);
			return E_FAIL;
		}
	}

	// マウスの生成
	if (m_pInputMouse == nullptr)
	{ // もしまだ生成されていないなら
		// マウスを生成
		m_pInputMouse = new CInputMouse;
		if (m_pInputMouse == nullptr)
		{ // 生成失敗
			MessageBox(hWnd, "マウスの生成に失敗しました！", "Failed", MB_ICONERROR);
			return E_FAIL;
		}

		// マウスの初期化
		hr = m_pInputMouse->Init(hInstance, hWnd);
		if (FAILED(hr))
		{ // マウスの初期化失敗
			MessageBox(hWnd, "マウスの初期化に失敗しました！", "Failed", MB_ICONERROR);
			return E_FAIL;
		}
	}

	// ジョイパッドの生成
	if (m_pJoypad == nullptr)
	{ // もしまだ生成されていないなら
		// ジョイパッドを生成
		m_pJoypad = new CJoypad;
		if (m_pJoypad == nullptr)
		{ // 生成失敗
			MessageBox(hWnd, "ジョイパッドの生成に失敗しました！", "Failed", MB_ICONERROR);
			return E_FAIL;
		}

		// ジョイパッドの初期化
		m_pJoypad->Init();
	}

	// デバッグ表示の生成
	if (m_pDebugProc == nullptr)
	{ // もしまだ生成されていないなら
		// デバッグ表示を生成
		m_pDebugProc = new CDebugProc;
		if (m_pDebugProc == nullptr)
		{ // 生成失敗
			MessageBox(hWnd, "デバッグ表示の生成に失敗しました！", "Failed", MB_ICONERROR);
			return E_FAIL;
		}

		// デバッグ表示の初期化
		hr = m_pDebugProc->Init(DEFAULT_SIZE, "PixelMplus12");
		if (FAILED(hr))
		{ // デバッグ表示の初期化失敗
			MessageBox(hWnd, "デバッグ表示の初期化に失敗しました！", "Failed", MB_ICONERROR);
			return E_FAIL;
		}
	}

	// 音声の生成
	if (m_pSound == nullptr)
	{ // もしまだ生成されていないなら
		// サウンドを生成
		m_pSound = new CSound;
		if (m_pSound == nullptr)
		{ // 生成失敗
			MessageBox(hWnd, "サウンドの生成に失敗しました！", "Failed", MB_ICONERROR);
			return E_FAIL;
		}

		// サウンドの初期化
		hr = m_pSound->Init(hWnd);
		if (FAILED(hr))
		{ // デバッグ表示の初期化失敗
			MessageBox(hWnd, "サウンドの初期化に失敗しました！", "Failed", MB_ICONERROR);
			return E_FAIL;
		}
	}

	// テクスチャの作成
	m_pTexture = new CTexture;
	m_pTexture->Load();

	// 各クラスのテクスチャの読み込み
	LoadAll();

	// ゲーム開始時処理呼び出し
	Start();

	// 成功
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CManager::Uninit(void)
{
	// 全オブジェクトの破棄, 終了処理
	CObject::ReleaseAll();

	// 各クラスのテクスチャの破棄
	UnloadAll();

	// テクスチャオブジェクトの破棄
	if (m_pTexture != nullptr)
	{ // NULLではなかった場合
		// テクスチャの破棄 + 終了処理
		m_pTexture->Unload();
		delete m_pTexture;
		m_pTexture = nullptr;
	}

	// サウンドオブジェクトの破棄
	if (m_pSound != nullptr)
	{ // NULLではなかった場合
		// サウンド表示の破棄 + 終了処理
		m_pSound->Uninit();
		delete m_pSound;
		m_pSound = nullptr;
	}

	// デバッグ表示オブジェクトの破棄
	if (m_pDebugProc != nullptr)
	{ // NULLではなかった場合
		// デバッグ表示の破棄 + 終了処理
		m_pDebugProc->Uninit();
		delete m_pDebugProc;
		m_pDebugProc = nullptr;
	}

	// ジョイパッドオブジェクトの破棄
	if (m_pJoypad != nullptr)
	{ // NULLではなかった場合
		// ジョイパッドの破棄 + 終了処理
		m_pJoypad->Uninit();
		delete m_pJoypad;
		m_pJoypad = nullptr;
	}

	// マウスオブジェクトの破棄
	if (m_pInputMouse != nullptr)
	{ // NULLではなかった場合
		// マウスの破棄 + 終了処理
		m_pInputMouse->Uninit();
		delete m_pInputMouse;
		m_pInputMouse = nullptr;
	}

	// キーボードオブジェクトの破棄
	if (m_pInputKeyboard != nullptr)
	{ // NULLではなかった場合
		// キーボードの破棄 + 終了処理
		m_pInputKeyboard->Uninit();
		delete m_pInputKeyboard;
		m_pInputKeyboard = nullptr;
	}

	// レンダラーオブジェクトの破棄
	if (m_pRenderer != nullptr)
	{ // NULLではなかった場合
		// レンダラーの破棄 + 終了処理
		m_pRenderer->Uninit();
		delete m_pRenderer;
		m_pRenderer = nullptr;
	}
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CManager::Update(void)
{
	static bool bCreate = false;		// 生成フラグ
	static bool bPause = false;			// ポーズフラグ
	static bool bStartButton = false;	// スタートボタンの点滅フラグ

	// キーボードの更新処理
	m_pInputKeyboard->Update();

	// マウスの更新処理
	m_pInputMouse->Update();

	// ジョイパッドの更新処理
	m_pJoypad->Update();

	// デバッグ表示の更新処理
	m_pDebugProc->Update();

	// FPS表示
	m_pDebugProc->Print("FPS : %d\n", m_nCountFPS);

	if (m_pInputMouse->GetTrigger(CInputMouse::KEY_LEFT) && bCreate == false)
	{ // 左クリック押下時
		if (m_pPrepare->GetType() != CPrepare::TYPE_MAX)
		{ // タイトル画面後
			m_pPrepare->Next();
			if (m_pPrepare->GetType() == CPrepare::TYPE_MAX)
			{ // 画面終了時、高速点滅開始
				bStartButton = true;
				m_pStartButton->ResetNumBlink();
				m_pStartButton->SetBlinkFrame(SB_BLINK_AFTER);
				m_pSound->Play(CSound::LABEL_SE_LEAVEREAL);
			}
		}
	}

	if (bStartButton == true && m_pStartButton->GetNumBlink() == END_BLINK_NUM)
	{ // 生成してタイトル画面非表示
		StartCreate();
		bCreate = true;
		m_pStartButton->SetDisp(false);
		m_pStartButton->SetBlinkFrame(-1);
		m_pPrepare->SetDisp(false);
		bStartButton = false;
	}

	if (bCreate && m_bStart)
	{ // 各オブジェクトが生成されていれば
		if (m_pPlayer->GetState() != CPlayer::STATE_DEATH)
		{ // プレイヤーが死んでいなければ、敵を生成
			EnemyGenerate();
		}

		if (m_pInputMouse->GetTrigger(CInputMouse::KEY_LEFT) == true && GetEnd() == true)
		{ // クリックされた且つゲームが終わっていれば、ゲームをリスタート
			Start();
			bCreate = false;
			bPause = false;
			m_bStart = false;
			m_nWaitCount = 0;
			SetEnd(false);
		}
	}

	if (m_pInputKeyboard->GetTrigger(DIK_P))
	{
		bPause = !bPause;
	}

	if (bPause == false)
	{
		// レンダラーの更新処理
		m_pRenderer->Update();
	}

	if (bCreate == true)
	{
		// オフセットの設定
		SetOffset();
	}

	// フレームカウンターを増加
	m_nCounterFrame++;
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CManager::Draw(void)
{
	// レンダラーの描画処理
	m_pRenderer->Draw();
}

//==================================================================================
// --- マネージャの取得処理 ---
//==================================================================================
CManager *CManager::GetInstance(void)
{
	static CManager manager;		// マネージャのオブジェクト (始めた呼ばれたときのみ生成)

	// マネージャへのポインタを返す
	return &manager;
}

//==================================================================================
// --- 各クラスのバッファ読み込み処理 ---
//==================================================================================
HRESULT CManager::LoadAll(void)
{
	// プレイヤーのテクスチャの読み込み
	CPlayer::Load();

	// 弾のテクスチャの読み込み
	CBullet::Load();

	// 爆発アニメーションテクスチャの読み込み
	CExplosion::Load();

	// 敵テクスチャの読み込み
	CEnemy::Load();

	// 数値テクスチャ読み込み
	CNumber::Load();

	// エフェクトテクスチャの読み込み
	CEffect::Load();

	// 逃避テクスチャの読み込み
	CEscape::Load();

	// 背景テクスチャの読み込み
	CBg::Load();

	// 準備のテクスチャの読み込み
	CPrepare::Load();

	// けっかのテクスチャの読み込み
	CResult::Load();

	// ゴールのテクスチャの読み込み
	CGoal::Load();

	// メッシュオービットのテクスチャの読み込み
	CMeshOrbit2D::Load();

	// スタートボタンのテクスチャの読み込み
	CStartButton::Load();

	return S_OK;
}

//==================================================================================
// --- 各クラスのバッファ解放処理 ---
//==================================================================================
void CManager::UnloadAll(void)
{
	// プレイヤーのテクスチャの読み込み
	CPlayer::Unload();

	// 弾のテクスチャの読み込み
	CBullet::Unload();

	// 爆発アニメーションテクスチャの読み込み
	CExplosion::Unload();

	// 敵テクスチャの読み込み
	CEnemy::Unload();

	// 数値テクスチャ読み込み
	CNumber::Unload();

	// エフェクトテクスチャの読み込み
	CEffect::Unload();

	// 逃避テクスチャの読み込み
	CEscape::Unload();

	// 背景テクスチャの読み込み
	CBg::Unload();

	// 準備のテクスチャの読み込み
	CPrepare::Unload();

	// けっかのテクスチャの読み込み
	CResult::Unload();

	// ゴールのテクスチャの読み込み
	CGoal::Unload();

	// スタートボタンのテクスチャの読み込み
	CStartButton::Unload();
}

//==================================================================================
// --- ゲーム開始時の共通処理 ---
//==================================================================================
void CManager::Start(void)
{
	// オブジェクトの初期化
	CObject::ReleaseAll();

	// タイトル画面表示
	m_pPrepare = CPrepare::Create();

	// スタートボタン表示
	m_pStartButton = CStartButton::Create(SB_BLINK_BEFORE);

	// タイトルBGM再生
	m_pSound->Stop();
	m_pSound->Play(CSound::LABEL_BGM_TITLE);
}

//==================================================================================
// --- ゲーム開始時の生成処理 ---
//==================================================================================
void CManager::StartCreate(void)
{
	D3DXVECTOR3 posGoal = PLAYER_POS;		// ゴールの位置
	posGoal.x += GOAL_OFFSET;

	// ゴール表示の為のオフセット設定
	m_offset = -D3DXVECTOR3(posGoal.x - PLAYER_POS.x, 0.0f, 0.0f);
	m_fSeconds = 0.0f;

	SetOffset();

	// 背景生成
	m_pBg = CBg::Create();

	// プレイヤー生成
	m_pPlayer = CPlayer::Create(PLAYER_POS);
	m_pPlayer->SetState(CPlayer::STATE_APPEAR);

	// スコア生成
	m_pScore = CScore::Create(D3DXVECTOR3(0, 50, 0), D3DXVECTOR2(250, 70), 8, 0);

	// スコア上部のポリゴン生成
	CObject2D *pScoreGuide = CObject2D::Create(D3DXVECTOR3(125, 25, 0), D3DXVECTOR2(270, 80));

	// テクスチャを読み込み、適用
	int nIdxTexture = m_pTexture->Register("data/TEXTURE/score.png");
	pScoreGuide->BindTexture(m_pTexture->GetAddress(nIdxTexture));

	// タイマー生成時の引数
	float fTimerWidth = 150.0f;		// タイマーの幅
	float fTimerHeight = 60.0f;		// タイマーの縦幅
	int nNumTimer = 3;				// タイマーの桁数
	int nTime = GAME_TIMER;			// タイマーの値

	// タイマーの生成
	CTimer::Create(D3DXVECTOR3((SCREEN_WIDTH * 0.5f) - (fTimerWidth * 0.5f), 50.0f, 0.0f),
		D3DXVECTOR2(fTimerWidth, fTimerHeight),
		nNumTimer,
		nTime);

	// タイマー上部のポリゴン生成
	CObject2D *pTimerGuide = CObject2D::Create(D3DXVECTOR3(SCREEN_WIDTH * 0.5f, 25.0f, 0.0f),
		D3DXVECTOR2(270, 80));

	// テクスチャを読み込み、適用
	nIdxTexture = m_pTexture->Register("data/TEXTURE/timer.png");
	pTimerGuide->BindTexture(m_pTexture->GetAddress(nIdxTexture));

	// タイマー右のポリゴン生成
	CObject2D *pMinuteGuide = CObject2D::Create(D3DXVECTOR3(SCREEN_WIDTH * 0.5f + (fTimerWidth * 0.75f), 85.0f, 0.0f),
		D3DXVECTOR2(270.0f, 80.0f));

	// テクスチャを読み込み、適用
	nIdxTexture = m_pTexture->Register("data/TEXTURE/minute.png");
	pMinuteGuide->BindTexture(m_pTexture->GetAddress(nIdxTexture));

	// ゴールの生成
	m_pGoal = CGoal::Create(posGoal, GOAL_SIZE);

	// ゲームBGM再生
	m_pSound->Stop();
	m_pSound->Play(CSound::LABEL_BGM_GAME);
}

//==================================================================================
// --- 敵のランダム生成処理 ---
//==================================================================================
void CManager::EnemyGenerate(void)
{
	CRand *pRand = CRand::GetInstance();
	static int nNextGenerateFrame = pRand->Generate(MAX_GENERATE_FRAME, MIN_GENERATE_FRAME);		// 敵の出現する間隔

	if (m_nCounterFrame % nNextGenerateFrame == 0)
	{ // 一定秒数経った場合
		// 出現する敵の総数を決定
		int nNumGenerate = pRand->Generate(MAX_GENERATE_NUM, MIN_GENERATE_NUM);
		for (int nCntEnemy = 0; nCntEnemy < nNumGenerate; nCntEnemy++)
		{
			D3DXVECTOR3 pos = VECTOR3_NULL;		// 出現位置
			float fSpeed = 0.0f;					// 移動速度
			float fRadius = 0.0f;					// サイズ
			CEnemy::TYPE type = CEnemy::TYPE_REAL;	// 出現タイプ

			// サイズを決定
			fRadius = pRand->Generate(MIN_RADIUS_ENEMY, MAX_RADIUS_ENEMY);

			if (pRand->Generate(FALSE, TRUE))
			{ // X軸の端から出現するなら
				// 出現位置を決定
				if (pRand->Generate(FALSE, TRUE))
				{ // 右端出現
					pos.x = -m_currentOffset.x + SCREEN_WIDTH;
				}
				else
				{ // 左端出現
					pos.x = -m_currentOffset.x;
				}

				pos.y = pRand->Generate(0.0f, static_cast<float>(SCREEN_HEIGHT));
			}
			else
			{ // Y軸の端から出現するなら
				// 出現位置を決定
				pos.x = pRand->Generate(0.0f, static_cast<float>(SCREEN_WIDTH)) - m_currentOffset.x;
				if (pRand->Generate(FALSE, TRUE))
				{ // 上端出現
					pos.y = 0.0f;
				}
				else
				{ // 下端出現
					pos.y = SCREEN_HEIGHT;
				}
			}

			// 速度を決定
			fSpeed = pRand->Generate(MIN_SPEED_ENEMY, MAX_SPEED_ENEMY);

			// 敵の生成
			CEnemy *pEnemy = CEnemy::Create(pos, VECTOR3_NULL, fSpeed, type);
			if (pEnemy != nullptr)
			{ // 生成されていれば、サイズ変更
				pEnemy->SetLength(fRadius);
			}
		}

		// 再度敵の出現する間隔を決定
		nNextGenerateFrame = pRand->Generate(MAX_GENERATE_FRAME, MIN_GENERATE_FRAME);
	}
}

//==================================================================================
// --- オフセットの適用処理 ---
//==================================================================================
void CManager::SetOffset(void)
{
	// オフセットを更新
	m_currentOffset = Vec3::Lerp(m_offset, VECTOR3_NULL, m_fSeconds);

	m_nWaitCount++;
	if (m_nWaitCount < WAIT_COUNT) return;

	if (m_bStart == false)
	{
		m_fSeconds += FIRST_SLIDE_SPD;
		if (m_fSeconds >= 1.0f)
		{
			m_fSeconds = 1.0f;
			m_bStart = true;
		}
	}
	else if (m_bEnd == false)
	{
		m_fSeconds -= SECOND_SLIDE_SPD;
		if (m_fSeconds <= 0.0f)
		{
			m_fSeconds = 0.0f;
			m_nWaitCount = 0;
		}
	}
}