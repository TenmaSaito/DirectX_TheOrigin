//==================================================================================
// 
// 現実逃避クラスのヘッダーファイル [escape.h]
// Author : TENMA SAITO
// Date   : 2026/5/20
// 
//==================================================================================
#ifndef _ESCAPE_H_
#define _ESCAPE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "main.h"
#include "object2D.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define DEFAULT_ESCAPE_SIZE		(D3DXVECTOR2(80.0f, 40.0f))		// エフェクトの基本半径
#define DEFAULT_ESCAPE_LIFE		(30)							// エフェクトの基本寿命

//**********************************************************************************
// *** エフェクトクラス ***
//**********************************************************************************
class CEscape : public CObject2D
{
public:
	// 現実逃避の種類
	typedef enum
	{
		TYPE_NORMAL = 0,		// 通常の現実逃避
		TYPE_NEAR,				// ギリギリの現実逃避
		TYPE_MAX
	} TYPE;

	CEscape(const int nPriority = DEFAULT_EFFECT_PRIORITY);
	~CEscape();

	static HRESULT Load(void);
	static void Unload(void);
	static CEscape* Create(const D3DXVECTOR3& pos,
		const TYPE type,
		const int nLife = DEFAULT_ESCAPE_LIFE,
		const D3DXVECTOR2 &size = DEFAULT_ESCAPE_SIZE);
	HRESULT Init(const D3DXVECTOR3 &pos, const int nLife, const D3DXVECTOR2 &size);
	void Uninit(void);
	void Update(void);
	void Draw(void);

private:
	static LPDIRECT3DTEXTURE9 m_apTexture[TYPE_MAX];	// 共有テクスチャ
	static const char *m_apTexturePath[TYPE_MAX];		// 共有テクスチャのパス
	int m_nLife;				// 体力
	D3DXVECTOR2 m_size;			// サイズ
	float m_fIncreaseSize;		// サイズの増加割合
};
#endif