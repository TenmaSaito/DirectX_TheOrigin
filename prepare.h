//==================================================================================
// 
// ゲーム開始前準備クラスのヘッダーファイル [prepare.h]
// Author : TENMA SAITO
// Date   : 2026/5/11
// 
//==================================================================================
#ifndef _PREPARE_H_		// インクルードガード
#define _PREPARE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "main.h"
#include "object2D.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define PREPARE_PRIORITY		(DEFAULT_BG_PRIORITY)		// プライオリティ

//**********************************************************************************
// *** プレイヤークラス ***
//**********************************************************************************
class CPrepare : public CObject2D
{
public:
	// 準備の種類
	typedef enum
	{
		TYPE_TITLE = 0,		// タイトル画面
		TYPE_MAX
	} TYPE;

	CPrepare(const int nPriority = PREPARE_PRIORITY);
	~CPrepare();

	static HRESULT Load(void);
	static void Unload(void);
	static CPrepare *Create(void);

	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void Next(void);
	TYPE GetType(void) const { return m_type; }

private:
	static LPDIRECT3DTEXTURE9 m_apTexture[TYPE_MAX];		// 共有テクスチャ
	static const char *m_apTexturePath[TYPE_MAX];		// 共有テクスチャのパス
	TYPE m_type;		// 現在のタイプ
};
#endif