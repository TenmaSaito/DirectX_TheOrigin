//==================================================================================
// 
// 敵クラスのヘッダーファイル [enemy.h]
// Author : TENMA SAITO
// Date   : 2026/5/16
// 
//==================================================================================
#ifndef _ENEMY_H_
#define _ENEMY_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "main.h"
#include "object2D.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define DEFAULT_ENEMY_PRIORITY		(3)		// 敵の基本優先順位

//**********************************************************************************
// *** 敵クラス ***
//**********************************************************************************
class CEnemy : public CObject2D
{
public:
	// 敵の種類
	typedef enum
	{
		TYPE_WORKING = 0,		// 労働
		TYPE_STUDYING,			// 勉学
		TYPE_EXAM,				// 試験
		TYPE_REAL,				// 現実
		TYPE_MAX
	} TYPE;

	CEnemy(const int nPriority = DEFAULT_ENEMY_PRIORITY);
	~CEnemy();

	static HRESULT Load(void);
	static void Unload(void);
	static CEnemy *Create(const D3DXVECTOR3 &pos);
	static CEnemy *Create(const D3DXVECTOR3 &pos, const D3DXVECTOR3 &rot, const float fSpeed, const TYPE type);
	static TYPE GetRandomType(void);

	HRESULT Init(void);
	HRESULT Init(const D3DXVECTOR3 &pos);
	HRESULT Init(const D3DXVECTOR3 &pos, const D3DXVECTOR3 &rot, const float fSpeed);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	bool CollsionPlayer(const D3DXVECTOR3 &pos);

private:
	static LPDIRECT3DTEXTURE9 m_apTexture[TYPE_MAX];	// 共有テクスチャ
	static const char *m_apTexturePath[TYPE_MAX];		// 共有テクスチャのパス
	D3DXVECTOR3 m_move;			// 移動量
	D3DXVECTOR3 m_moveRot;		// 回転移動量
	float m_fSpeed;				// 移動速度
};
#endif