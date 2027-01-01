//==================================================================================
// 
// オブジェクトクラスのヘッダーファイル [object.h]
// Author : TENMA SAITO
// Date   : 2026/5/8
// 
//==================================================================================
#ifndef _OBJECT_H_		// インクルードガード
#define _OBJECT_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "main.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define MAX_OBJPRIORITY			(8)			// 優先順位の総数
#define MAX_OBJECT				(2048)		// オブジェクトの最大数
#define DEFAULT_BG_PRIORITY		(0)			// 背景の優先順位
#define DEFAULT_OBJ_PRIORITY	(3)			// オブジェクトの優先順位
#define DEFAULT_EFFECT_PRIORITY	(4)			// エフェクト関連の優先順位
#define DEFAULT_UI_PRIORITY		(6)			// UIの基本優先順位

//**********************************************************************************
// *** オブジェクトクラス ***
//**********************************************************************************
class CObject
{
public:
	// オブジェクトの種類
	typedef enum
	{
		TYPE_NONE = 0,		// 無し
		TYPE_PLAYER,		// プレイヤー
		TYPE_ENEMY,			// 敵
		TYPE_BULLET,		// 弾
		TYPE_SCORE,			// スコア
		TYPE_EFFECT,		// エフェクト
		TYPE_MAX
	} TYPE;

	CObject(const int nPriority = DEFAULT_OBJ_PRIORITY);
	virtual ~CObject();

	virtual HRESULT Init(void) { return S_OK; }
	virtual void Uninit(void) {}
	virtual void Update(void) {}
	virtual void Draw(void) {}
	void SetType(const TYPE type) { m_type = type; }
	TYPE GetType(void) const { return m_type; }

	static void ReleaseAll(void);
	static void UpdateAll(void);
	static void DrawAll(void);
	static int GetNumAll(void);
	static CObject *GetObject(const int nPriority, const int nIdx) { return m_apObject[nPriority][nIdx]; }

protected:
	void Release(void);

private:
	static CObject *m_apObject[MAX_OBJPRIORITY][MAX_OBJECT];		// オブジェクトへのポインタ
	static int m_nNumAll;										// オブジェクトの総数
	int m_nPriority;	// 優先順位の位置
	int m_nID;			// 自分自身のID
	TYPE m_type;		// オブジェクトタイプ
};

#endif