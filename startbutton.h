//==================================================================================
// 
// スタートボタンクラスのヘッダーファイル [startbutton.h]
// Author : TENMA SAITO
// Date   : 2026/5/11
// 
//==================================================================================
#ifndef _STARTBUTTON_H_		// インクルードガード
#define _STARTBUTTON_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "main.h"
#include "object2D.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************

//**********************************************************************************
// *** スタートボタンクラス ***
//**********************************************************************************
class CStartButton : public CObject2D
{
public:
	CStartButton(const int nPriority = DEFAULT_UI_PRIORITY);
	~CStartButton();

	static HRESULT Load(void);
	static void Unload(void);
	static CStartButton *Create(const int nBlinkFrame);

	HRESULT Init(const int nBlinkFrame);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetBlinkFrame(const int nBlinkFrame) { m_nBlinkFrame = nBlinkFrame; }
	int GetNumBlink(void) const { return m_nNumBlink; }
	void ResetNumBlink(void) { m_nNumBlink = 0; }

private:
	static LPDIRECT3DTEXTURE9 m_pTexture;		// 共有テクスチャ
	int m_nCounterFrame;		// フレームカウンタ
	int m_nBlinkFrame;			// 点滅のフレーム間隔
	int m_nNumBlink;		// 点滅数
};
#endif