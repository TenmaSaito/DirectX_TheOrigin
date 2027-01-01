//==================================================================================
// 
// オブジェクトクラスのソースファイル [object.cpp]
// Author : TENMA SAITO
// Date   : 2026/5/8
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object.h"
#include "renderer.h"

//**********************************************************************************
// *** 静的メンバ変数宣言 ***
//**********************************************************************************
CObject *CObject::m_apObject[MAX_OBJPRIORITY][MAX_OBJECT];		// オブジェクトへのポインタ
int CObject::m_nNumAll = 0;						// オブジェクトの総数

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CObject::CObject(const int nPriority)
{
	for (int nCntObject = 0; nCntObject < MAX_OBJECT; nCntObject++)
	{ // 配列の総数分繰り返す
		if (m_apObject[nPriority][nCntObject] == NULL)
		{ // NULLだった場合、配列に代入
			// ポインタ配列に自身のポインタを追加
			m_apObject[nPriority][nCntObject] = this;

			// 優先順位の保存
			m_nPriority = nPriority;

			// IDを設定
			m_nID = nCntObject;

			// オブジェクトの総数を増やす
			m_nNumAll++;

			// ループ終了
			break;
		}
	}
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CObject::~CObject()
{
}

//==================================================================================
// --- 全オブジェクトの解放処理 ---
//==================================================================================
void CObject::ReleaseAll(void)
{
	for (int nCntPriority = 0; nCntPriority < MAX_OBJPRIORITY; nCntPriority++)
	{ // 優先順位の総数分繰り返し
		for (int nCntObject = 0; nCntObject < MAX_OBJECT; nCntObject++)
		{ // オブジェクトの総数分繰り返し
			// NULLではなかった場合
			if (m_apObject[nCntPriority][nCntObject] != NULL)
			{ // オブジェクトの終了処理
				m_apObject[nCntPriority][nCntObject]->Uninit();
			}
		}
	}
}

//==================================================================================
// --- 全オブジェクトの更新処理 ---
//==================================================================================
void CObject::UpdateAll(void)
{
	for (int nCntPriority = 0; nCntPriority < MAX_OBJPRIORITY; nCntPriority++)
	{ // 優先順位の総数分繰り返し
		for (int nCntObject = 0; nCntObject < MAX_OBJECT; nCntObject++)
		{ // オブジェクトの総数分繰り返し
			// NULLではなかった場合
			if (m_apObject[nCntPriority][nCntObject] != NULL)
			{ // オブジェクトの更新処理
				m_apObject[nCntPriority][nCntObject]->Update();
			}
		}
	}
}

//==================================================================================
// --- 全オブジェクトの描画処理 ---
//==================================================================================
void CObject::DrawAll(void)
{
	for (int nCntPriority = 0; nCntPriority < MAX_OBJPRIORITY; nCntPriority++)
	{ // 優先順位の総数分繰り返し
		for (int nCntObject = 0; nCntObject < MAX_OBJECT; nCntObject++)
		{ // オブジェクトの総数分繰り返し
			// NULLではなかった場合
			if (m_apObject[nCntPriority][nCntObject] != NULL)
			{ // オブジェクトの描画処理
				m_apObject[nCntPriority][nCntObject]->Draw();
			}
		}
	}
}

//==================================================================================
// --- オブジェクトの総数取得処理 ---
//==================================================================================
int CObject::GetNumAll(void)
{
	return m_nNumAll;
}

//==================================================================================
// --- 自身の解放処理 ---
//==================================================================================
void CObject::Release(void)
{
	if (m_apObject[m_nPriority][m_nID] != NULL)
	{ // 配列がNULLじゃなかったら (未解放なら)
		// 元居た配列にNULLを代入
		m_apObject[m_nPriority][m_nID] = NULL;

		// 自分自身を破棄
		delete this;

		// オブジェクトの総数を減らす
		m_nNumAll--;
	}
}