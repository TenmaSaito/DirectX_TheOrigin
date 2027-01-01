//==================================================================================
// 
// 弾クラスのヘッダーファイル [bullet.h]
// Author : TENMA SAITO
// Date   : 2026/5/18
// 
//==================================================================================
#ifndef _BULLET_H_
#define _BULLET_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "main.h"
#include "object2D.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define DEFAULT_BULLET_PRIORITY		(2)			// 弾の基本優先順位
#define DEFAULT_BULLET_LIFE			(10)		// 弾の基本寿命

//**********************************************************************************
// *** 弾クラス ***
//**********************************************************************************
class CBullet : public CObject2D
{
public:
	// 敵の種類
	typedef enum
	{
		TYPE_PLAYING = 0,		// ゲーム
		TYPE_SLEEPING,			// 睡眠
		TYPE_DRINKING,			// 飲酒
		TYPE_GORAKU,			// 娯楽
		TYPE_MAX
	} TYPE;

	CBullet(const int nPriority = DEFAULT_BULLET_PRIORITY);
	~CBullet();

	static HRESULT Load(void);
	static void Unload(void);
	static CBullet *Create(const TYPE type,
		const D3DXVECTOR3 &pos, 
		const int nLife = DEFAULT_BULLET_LIFE, 
		const D3DXVECTOR3 &rot = VECTOR3_NULL,
		const D3DXVECTOR3 &move = VECTOR3_NULL);
	static TYPE GetRandomType(void);

	HRESULT Init(const D3DXVECTOR3 &pos, const int nLife, const D3DXVECTOR3 &rot, const D3DXVECTOR3 &move);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	bool CollisionEnemy(const D3DXVECTOR3 &pos);

private:
	static LPDIRECT3DTEXTURE9 m_apTexture[TYPE_MAX];	// 共有テクスチャ
	static const char *m_apTexturePath[TYPE_MAX];		// 共有テクスチャのパス
	D3DXVECTOR3 m_move;			// 移動量
	int m_nLife;				// 体力
	int m_nCounter;				// フレームカウンター
};
#endif