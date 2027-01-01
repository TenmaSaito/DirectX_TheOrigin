//==================================================================================
// 
// マネージャクラスのヘッダーファイル [manager.h]
// Author : TENMA SAITO
// Date   : 2026/5/12
// 
//==================================================================================
#ifndef _MANAGER_H_		// インクルードガード
#define _MANAGER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "main.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CRenderer;		
class CInputKeyboard;	
class CInputMouse;		
class CJoypad;			
class CDebugProc;		
class CSound;			
class CTexture;			
class CPlayer;			
class CScore;			
class CPrepare;			
class CGoal;			
class CBg;		
class CStartButton;

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define GOAL_OFFSET				(5000.0f)	// ゴールのX軸のずれ

//**********************************************************************************
// *** マネージャクラス ***
//**********************************************************************************
class CManager
{
public:
	HRESULT Init(const HINSTANCE hInstance,
		const HWND hWnd, 
		const BOOL bWindow);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetEnd(bool bEnd) { m_bEnd = bEnd; }
	bool GetEnd(void) { return m_bEnd; }
	bool GetStart(void) { return m_bStart; }
	void SetFPS(const int nFPS) { m_nCountFPS = nFPS; }
	int GetFPS(void) { return m_nCountFPS; }
	CRenderer *GetRenderer(void) const { return m_pRenderer; }
	CInputKeyboard *GetInputKeyboard(void) const { return m_pInputKeyboard; }
	CInputMouse *GetInputMouse(void) const { return m_pInputMouse; }
	CJoypad *GetJoypad(void) const { return m_pJoypad; }
	CDebugProc *GetDebugProc(void) const { return m_pDebugProc; }
	CSound *GetSound(void) const { return m_pSound; }
	CTexture *GetTexture(void) const { return m_pTexture; }
	CPlayer *GetPlayer(void) const { return m_pPlayer; }
	CScore *GetScore(void) const { return m_pScore; }
	CGoal *GetGoal(void) const { return m_pGoal; }
	CBg *GetBg(void) const { return m_pBg; }
	CStartButton *GetStartButton(void) const { return m_pStartButton; }
	HWND GetWindowHandle(void) const { return m_hWnd; }
	D3DXVECTOR3 GetOffset(void) const { return m_currentOffset; }

	static CManager *GetInstance(void);

private:
	CManager();
	~CManager();

	HRESULT LoadAll(void);
	void UnloadAll(void);
	void Start(void);
	void StartCreate(void);
	void EnemyGenerate(void);
	void SetOffset(void);

	HWND m_hWnd;						// ウィンドウハンドル
	CRenderer *m_pRenderer;				// レンダラーオブジェクトへのポインタ
	CInputKeyboard *m_pInputKeyboard;	// キーボードオブジェクトへのポインタ
	CInputMouse *m_pInputMouse;			// マウスオブジェクトへのポインタ
	CJoypad *m_pJoypad;					// ジョイパッドオブジェクトへのポインタ
	CDebugProc *m_pDebugProc;			// デバッグ表示オブジェクトへのポインタ
	CSound *m_pSound;					// サウンドオブジェクトへのポインタ
	CTexture *m_pTexture;				// テクスチャ管理オブジェクトへのポインタ
	CPlayer *m_pPlayer;					// プレイヤーオブジェクトへのポインタ
	CScore *m_pScore;					// スコアオブジェクトへのポインタ
	CPrepare *m_pPrepare;				// 準備オブジェクトのポインタ
	CGoal *m_pGoal;						// ゴールオブジェクトへのポインタ
	CBg *m_pBg;							// 背景オブジェクトへのポインタ
	CStartButton *m_pStartButton;		// スタートボタンへのポインタ
	int m_nCountFPS;					// FPSカウント
	int m_nCounterFrame;				// フレームカウンター
	int m_nWaitCount;					// 線形補間待機カウント
	bool m_bEnd;						// 終了フラグ
	bool m_bStart;						// 開始フラグ
	D3DXVECTOR3 m_offset;				// 各オブジェクトのオフセット
	D3DXVECTOR3 m_currentOffset;		// 現在のオフセット
	float m_fSeconds;					// オフセットの線形補間用変数
};
#endif