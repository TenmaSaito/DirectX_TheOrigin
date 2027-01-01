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
#include "bullet.h"
#include "manager.h"
#include "renderer.h"
#include "sound.h"
#include "explosion.h"
#include "enemy.h"
#include "vec2math.h"
#include "vec3math.h"
#include "effect.h"
#include "particle.h"
#include "escape.h"
#include "score.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define INIT_MOVE			(5.0f)		// 弾の速度
#define INIT_SIZE			(60.0f)		// 弾のサイズ
#define INIT_LIFE			(100)		// 弾の体力
#define EXPANSION_ATDEATH	(1.75f)		// 死亡時の半径拡大係数
#define EXPLOSION_SPD		(3)			// アニメーション速度
#define SCORE_INCREASE		(150)		// 敵を倒したときの点数
#define SCORE_INCREASE_NEAR	(500)		// ギリギリで敵を倒したときの点数
#define NEAR_LEAVEEFFECT	(10)		// 出現後、一定フレーム以内に敵とぶつかった際に出現する特殊エフェクトの猶予フレーム
#define TEX_PATH			"data/TEXTURE/bullet000.png"			// 弾のテクスチャ
#define PARTICLE_COLOR		(D3DXCOLOR(0.7f, 0.7f, 0.0f, 1.0f))		// パーティクルの色	
#define PARTICLE_COLOR_NEAR	(D3DXCOLOR(0.35f, 0.35f, 1.0f, 1.0f))	// ギリ回避時のパーティクルの色	

//**********************************************************************************
// *** 静的メンバ変数 ***
//**********************************************************************************
LPDIRECT3DTEXTURE9 CBullet::m_apTexture[TYPE_MAX] = {};			// 共有テクスチャ
const char *CBullet::m_apTexturePath[TYPE_MAX] =
{
	"data/TEXTURE/playing.png",		// ゲームテクスチャ
	"data/TEXTURE/sleeping.png",	// 睡眠テクスチャ
	"data/TEXTURE/drinking.png",	// 飲酒テクスチャ
	"data/TEXTURE/goraku.png",	// 娯楽テクスチャ
};

//==================================================================================
// --- テクスチャの読み込み処理 ---
//==================================================================================
HRESULT CBullet::Load(void)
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
void CBullet::Unload(void)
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
// --- 弾の生成処理 ---
//==================================================================================
CBullet *CBullet::Create(const TYPE type, 
	const D3DXVECTOR3 &pos, 
	const int nLife, 
	const D3DXVECTOR3 &rot, 
	const D3DXVECTOR3 &move)
{
	CBullet *pBullet = NULL;		// 生成したオブジェクトへのポインタ

	if (CObject::GetNumAll() >= MAX_OBJECT)
	{ // オブジェクトの総数が配列の最大数だった場合
		// 生成せずにNULLを返す
		return NULL;
	}

	// オブジェクトの生成
	pBullet = new CBullet;
	if (pBullet == NULL)
	{ // 生成に失敗した場合、NULLを返す
		return NULL;
	}

	// 初期化処理
	pBullet->Init(pos, nLife, rot, move);

	// テクスチャを割り当て
	pBullet->BindTexture(m_apTexture[type]);

	return pBullet;
}

//==================================================================================
// --- ランダムなタイプ取得処理 ---
//==================================================================================
CBullet::TYPE CBullet::GetRandomType(void)
{
	int nType = rand() % CBullet::TYPE_MAX;		// タイプ
	return static_cast<TYPE>(nType);
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CBullet::CBullet(const int nPriority) : CObject2D(nPriority)
{
	// メンバ変数をクリア
	m_move = VECTOR3_NULL;
	m_nLife = 0;
	m_nCounter = 0;

	// タイプを指定
	SetType(TYPE_BULLET);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CBullet::~CBullet()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CBullet::Init(const D3DXVECTOR3 &pos, const int nLife, const D3DXVECTOR3 &rot, const D3DXVECTOR3 &move)
{
	HRESULT hr = S_OK;	// 関数の結果
	VERTEX_2D *pVtx = NULL;		// 頂点情報へのポインタ
	CManager *pManager = CManager::GetInstance();		// マネージャへのポインタ

	// 親クラスの初期化
	hr = CObject2D::Init(pos, rot, D3DXVECTOR2(INIT_SIZE, INIT_SIZE));

	// オフセット設定
	CObject2D::SetOffset(pManager->GetOffset());

	// 加速度を保存
	m_move = move;

	// 体力を設定
	m_nLife = INIT_LIFE;

	// フレームカウンターを初期化
	m_nCounter = 0;

	// 初期化結果を返す
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CBullet::Uninit(void)
{
	// 親クラスの終了処理を呼ぶ
	CObject2D::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CBullet::Update(void)
{
	CManager *pManager = CManager::GetInstance();	// マネージャへのポインタ
	CScore *pScore = pManager->GetScore();			// スコアへのポインタ
	CSound *pSound = pManager->GetSound();			// サウンドへのポインタ
	D3DXVECTOR3 pos = CObject2D::GetPosition();		// 弾の位置
	int nLifeEffect = 10;		// エフェクトの体力
	float fRadiusEffect = 15;	// エフェクトの半径
	CParticle *pParticle;		// 生成したパーティクルへのポインタ

	// 位置を更新
	pos += m_move;
	CObject2D::SetPosition(pos);
	CObject2D::SetOffset(pManager->GetOffset());

	// 敵との当たり判定
	if (CollisionEnemy(pos))
	{ // 敵と当たったなら、処理終了
		// 逃避演出
		if (m_nCounter <= NEAR_LEAVEEFFECT)
		{ // 特殊演出
			CEscape::Create(pos, CEscape::TYPE_NEAR);

			// パーティクルを設置
			pParticle = CParticle::Create(pos, 5, 30.0f, 40);
			if (pParticle != nullptr)
			{ // 生成に成功していれば、色を変更
				pParticle->SetColor(PARTICLE_COLOR_NEAR);
			}

			if (pScore != nullptr)
			{ // スコアを加算
				pScore->AddScore(SCORE_INCREASE_NEAR);
			}
		}
		else
		{ // 通常演出
			CEscape::Create(pos, CEscape::TYPE_NORMAL);

			if (pScore != nullptr)
			{ // スコアを加算
				pScore->AddScore(SCORE_INCREASE);
			}
		}

		// 現実逃避音再生
		pSound->Play(CSound::LABEL_SE_LEAVEREAL);

		// 自身を終了
		CBullet::Uninit();

		return;
	}

	m_nLife--;
	if (m_nLife <= 0)
	{ // 寿命が尽きたら、死ぬ
		// パーティクル生成
		pParticle = CParticle::Create(pos, 5, 25.0f, 150);
		if (pParticle != nullptr)
		{ // 生成に成功していれば、色を変更
			pParticle->SetColor(PARTICLE_COLOR);
		}

		// 死亡時に対角線の長さを少し拡大して再度敵との当たり判定を取る
		CObject2D::SetLength(CObject2D::GetLength() * EXPANSION_ATDEATH);
		CollisionEnemy(pos);

		CBullet::Uninit();
	}
	else
	{ // 生きていれば、フレームカウンターを増加
		m_nCounter++;
	}
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CBullet::Draw(void)
{
	// 親クラスの描画処理を呼ぶ
	CObject2D::Draw();
}

//==================================================================================
// --- 当たり判定処理 ---
//==================================================================================
bool CBullet::CollisionEnemy(const D3DXVECTOR3 &pos)
{
	CObject *pObj;		// オブジェクトへのポインタ

	for (int nCntObject = 0; nCntObject < MAX_OBJECT; nCntObject++)
	{ // オブジェクトの総数分回す
		// オブジェクト取得
		pObj = CObject::GetObject(DEFAULT_ENEMY_PRIORITY, nCntObject);
		if (pObj != NULL)
		{ // NULLではなかった場合
			CObject::TYPE objType = pObj->GetType();
			if (objType == TYPE_ENEMY)
			{ // 敵のタイプだった場合
				CObject2D *pEnemy;			// ダウンキャスト用ポインタ
				D3DXVECTOR3 posEnemy;	// 敵の位置
				float fLengthEnemy;		// 敵の半径
				float fLength;			// 弾の半径
 
				// ポインタをダウンキャスト
				pEnemy = static_cast<CObject2D*>(pObj);

				// 敵の位置を取得
				posEnemy = pEnemy->GetPosition();

				// 敵の対角線の長さを取得
				fLengthEnemy = pEnemy->GetLength();

				// 自身の対角線の長さを取得
				fLength = CObject2D::GetLength();
				if (Vec3::Length(pos, posEnemy) <= (fLengthEnemy + fLength))
				{ // 対角線の長さの合計よりも近くにいた場合
					// 爆発アニメーション設置
					CExplosion::Create(posEnemy + CManager::GetInstance()->GetOffset() , EXPLOSION_SPD);

					// 敵を終了
					pEnemy->Uninit();
					
					return true;
				}
			}
		}
	}

	// 誰一人として当たっていない
	return false;
}