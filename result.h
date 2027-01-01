//==================================================================================
// 
// 結果クラスのヘッダーファイル [result.h]
// Author : TENMA SAITO
// Date   : 2026/5/11
// 
//==================================================================================
#ifndef _RESULT_H_		// インクルードガード
#define _RESULT_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "main.h"
#include "object2D.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************

//**********************************************************************************
// *** プレイヤークラス ***
//**********************************************************************************
class CResult : public CObject2D
{
public:
	typedef enum
	{
		RESULT_GAMEOVER,
		RESULT_GAMECLEAR,
		RESULT_MAX
	}RESULT;

	CResult(const int nPriority = DEFAULT_UI_PRIORITY);
	~CResult();

	static HRESULT Load(void);
	static void Unload(void);
	static CResult *Create(const RESULT type);

	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);

private:
	static LPDIRECT3DTEXTURE9 m_apTexture[RESULT_MAX];	// 共有テクスチャ
	static const char* m_apTexturePath[RESULT_MAX];		// 共有テクスチャのパス
};
#endif