//==================================================================================
// 
// テクスチャクラスのヘッダーファイル [texture.h]
// Author : TENMA SAITO
// Date   : 2026/6/1
// 
//==================================================================================
#ifndef _TEXTURE_H_		// インクルードガード
#define _TEXTURE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "main.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define MAX_TEXTURE		(256)		// テクスチャの読み込める数

//**********************************************************************************
// *** テクスチャクラス ***
//**********************************************************************************
class CTexture
{
public:
	// 予め読み込む共通テクスチャ
	typedef enum
	{
		PRELOAD_NULL = 0,		// NULLテクスチャ
		PRELOAD_MAX
	} PRELOAD;

	CTexture();
	~CTexture();

	HRESULT Load(void);
	void Unload(void);
	int Register(const char *pFileName);
	LPDIRECT3DTEXTURE9 GetAddress(const int nIdx);

private:
	int Load(const char *pFileName);

	LPDIRECT3DTEXTURE9 m_apTexture[MAX_TEXTURE];		// テクスチャの管理配列ポインタ
	char *m_apFileName[MAX_TEXTURE];					// 読み込んだテクスチャのファイル名
	static const char *m_apPreloadFileName[PRELOAD_MAX];	// 予め読み込むファイル名
	static int m_nNumAll;									// 読み込んだテクスチャの総数
};
#endif