//==================================================================================
// 
// プレイヤークラスのヘッダーファイル [player.h]
// Author : TENMA SAITO
// Date   : 2026/5/11
// 
//==================================================================================
#ifndef _PLAYER_H_		// インクルードガード
#define _PLAYER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "main.h"
#include "object2D.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define DEFAULT_PLAYER_PRIORITY		(3)			// プレイヤーの基本優先順位

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CMeshOrbit2D;

//**********************************************************************************
// *** プレイヤークラス ***
//**********************************************************************************
class CPlayer : public CObject2D
{
public:
	// プレイヤーの状態
	typedef enum
	{
		STATE_NONE = 0,		// 無し
		STATE_NORMAL,		// 通常時
		STATE_APPEAR,		// 出現時
		STATE_DEATH,		// 死亡時
		STATE_MAX
	} STATE;

	CPlayer(const int nPriority = DEFAULT_PLAYER_PRIORITY);
	~CPlayer();

	static HRESULT Load(void);
	static void Unload(void);
	static CPlayer *Create(const D3DXVECTOR3 &pos);

	HRESULT Init(const D3DXVECTOR3 &pos);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetState(const STATE state);
	STATE GetState(void) const { return m_state; }

private:
	static LPDIRECT3DTEXTURE9 m_pTexture;		// 共有テクスチャ
	static int m_aStateCount[STATE_MAX];		// 各状態の初期カウント
	CMeshOrbit2D *m_pOrbit2D;	// メッシュオービットへのポインタ
	D3DXVECTOR3 m_move;			// 移動量
	D3DXVECTOR3 m_distRot;		// 目標の角度
	STATE m_state;				// 状態
	int m_nCounterState;		// 状態カウンター
	int m_nCounterShot;			// 弾を発射する間隔の制御用カウンター
};
#endif