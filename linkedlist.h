//==================================================================================
// 
// 双方向リストクラスのヘッダーファイル [linkedlist.h]
// Author : TENMA SAITO
// Date   : 2026/5/11
// 
//==================================================================================
#ifndef _LINKEDLIST_H_
#define _LINKEDLIST_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "main.h"
#include <type_traits>

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define CLLO_ASSERT_MESSAGE		"T must be derived from CLinkedListObject."				// エラー文
#define CLLO_ASSERT_EXPR		std::is_base_of<CLinkedListObject<T>, T>::value			// アサーション定数式
#define CLLO_ASSERT(expr, msg)	static_assert(expr, msg)								// アサーションマクロ

//**********************************************************************************
// *** 双方向リストクラス (継承すると自動的にリスト構造化する) ***
// (※ 未継承の場合は使用できない (int等))
//**********************************************************************************
template<class T> class CLinkedListObject
{
public:
	int GetID(void) const;
	T *GetPrev(void) const;
	T *GetNext(void) const;

	static T *Find(const int &rID);
	static T *GetHead(void);
	static T *GetLast(void);
	static int GetNumAll(void);

protected:
	CLinkedListObject();
	virtual ~CLinkedListObject();

	void Release(void);

private:
	static CLinkedListObject *&GetHeadReference(void);
	static CLinkedListObject *&GetLastReference(void);
	static int &GetNumAllReference(void);

	CLinkedListObject *m_pPrev;		// ひとつ前のオブジェクトへのポインタ
	CLinkedListObject *m_pNext;		// ひとつ後のオブジェクトへのポインタ
	int m_nID;		// オブジェクト番号
};

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
template<class T> CLinkedListObject<T>::CLinkedListObject()
{
	// class TがCLinkedListObjectを継承したクラスか確認
	CLLO_ASSERT(CLLO_ASSERT_EXPR, CLLO_ASSERT_MESSAGE);

	// メンバ変数をクリア
	m_pPrev = NULL;
	m_pNext = NULL;
	m_nID = -1;

	// 各静的変数への参照を取得
	int &rNumAll = GetNumAllReference();	// 総数への参照を取得
	CLinkedListObject<T> *&rpHead = GetHeadReference();		// 一番先頭のオブジェクトのポインタの参照を取得
	CLinkedListObject<T> *&rpLast = GetLastReference();		// 一番最後尾のオブジェクトのポインタの参照を取得

	if (rpHead == NULL)
	{ // リストの一番先頭に生成したオブジェクトなら
		// 自身のポインタを保存
		rpHead = this;
	}

	if (rpLast != NULL)
	{ // 一つでもオブジェクトが存在する場合 (最後尾が存在する場合)
		// リストの一番最後尾のオブジェクトのNextに自身のポインタを代入
		rpLast->m_pNext = this;
	}

	// リストの一番最後のポインタを保存
	m_pPrev = rpLast;

	// リストの一番最後のオブジェクトへのポインタに自身のポインタを登録
	rpLast = this;

	// オブジェクト番号を保存
	m_nID = rNumAll;

	// 最大数増加
	rNumAll++;
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
template<class T> CLinkedListObject<T>::~CLinkedListObject()
{
}

//==================================================================================
// --- リストのID取得処理 ---
//==================================================================================
template<class T> int CLinkedListObject<T>::GetID(void) const
{
	// class TがCLinkedListObjectを継承したクラスか確認
	CLLO_ASSERT(CLLO_ASSERT_EXPR, CLLO_ASSERT_MESSAGE);

	return m_nID;
}

//==================================================================================
// --- ひとつ前のオブジェクトへのポインタ取得処理 ---
//==================================================================================
template<class T> T *CLinkedListObject<T>::GetPrev(void) const
{
	// class TがCLinkedListObjectを継承したクラスか確認
	CLLO_ASSERT(CLLO_ASSERT_EXPR, CLLO_ASSERT_MESSAGE);

	// 型変換
	return static_cast<T*>(m_pPrev);
}

//==================================================================================
// --- ひとつ先のオブジェクトへのポインタ取得処理 ---
//==================================================================================
template<class T> T *CLinkedListObject<T>::GetNext(void) const
{
	// class TがCLinkedListObjectを継承したクラスか確認
	CLLO_ASSERT(CLLO_ASSERT_EXPR, CLLO_ASSERT_MESSAGE);

	return static_cast<T*>(m_pNext);
}

//==================================================================================
// --- IDによるリスト検索処理 ---
//==================================================================================
template<class T> T *CLinkedListObject<T>::Find(const int &rID)
{
	// class TがCLinkedListObjectを継承したクラスか確認
	CLLO_ASSERT(CLLO_ASSERT_EXPR, CLLO_ASSERT_MESSAGE);

	T *pFind = GetHead();		// リストの先頭取得

	while (1)
	{ // リストの総数分繰り返す
		if (pFind == NULL)
		{ // リストの終端に着いた場合、ループ終了
			break;
		}

		if (pFind->m_nID == rID)
		{ // 同じIDを持ったオブジェクトを見つけた場合、ループ終了
			break;
		}

		// リストを次に進める
		pFind = pFind->GetNext();
	}

	// 検索結果を返す
	return pFind;
}

//==================================================================================
// --- リストの総数取得処理 ---
//==================================================================================
template<class T> int CLinkedListObject<T>::GetNumAll(void)
{
	// class TがCLinkedListObjectを継承したクラスか確認
	CLLO_ASSERT(CLLO_ASSERT_EXPR, CLLO_ASSERT_MESSAGE);

	// 総数を参照して値として返す
	return GetNumAllReference();
}

//==================================================================================
// --- 解放処理 ---
//==================================================================================
template<class T> void CLinkedListObject<T>::Release(void)
{
	// class TがCLinkedListObjectを継承したクラスか確認
	CLLO_ASSERT(CLLO_ASSERT_EXPR, CLLO_ASSERT_MESSAGE);

	// 各静的変数への参照を取得
	int &rNumAll = GetNumAllReference();	// 総数への参照を取得
	CLinkedListObject<T> *&rpHead = GetHeadReference();		// 一番先頭のオブジェクトのポインタの参照を取得
	CLinkedListObject<T> *&rpLast = GetLastReference();		// 一番最後尾のオブジェクトのポインタの参照を取得

	if (m_pPrev != NULL)
	{ // もし自身の前にオブジェクトがあるなら
		// 一つ前のオブジェクトのポインタに、次のオブジェクトのポインタを代入
		m_pPrev->m_pNext = m_pNext;
	}
	else
	{ // もし自身がリストの一番先頭のオブジェクトなら
		// 次のオブジェクトを一番先頭に設定
		rpHead = m_pNext;
		if (m_pNext != NULL)
		{ // リストの次にオブジェクトが存在する場合
			// 次のオブジェクトの一つ前のポインタをNULLにする
			m_pNext->m_pPrev = NULL;
		}
	}

	if (m_pNext != NULL)
	{ // もし自身の先にオブジェクトがあるなら
		// 一つ先のオブジェクトのポインタに、一つ前のオブジェクトのポインタを代入
		m_pNext->m_pPrev = m_pPrev;
	}
	else
	{ // もし自身がリストの一番最後のオブジェクトなら
		// 一つ先のオブジェクトを一番最初に設定
		rpLast = m_pPrev;
		if (m_pPrev != NULL)
		{ // リストの前にオブジェクトが存在する場合
			// 一つ前のオブジェクトの次のポインタをNULLにする
			m_pPrev->m_pNext = NULL;
		}
	}

	// 自分自身を消す
	delete this;

	// 総数を減らす
	rNumAll--;
}

//==================================================================================
// --- リストの一番先頭のオブジェクトへのポインタ取得処理 ---
//==================================================================================
template<class T> T *CLinkedListObject<T>::GetHead(void)
{
	// class TがCLinkedListObjectを継承したクラスか確認
	CLLO_ASSERT(CLLO_ASSERT_EXPR, CLLO_ASSERT_MESSAGE);

	// 先頭ポインタを返す
	return static_cast<T*>(GetHeadReference());
}

//==================================================================================
// --- リストの一番最後尾のオブジェクトへのポインタ取得処理 ---
//==================================================================================
template<class T> T *CLinkedListObject<T>::GetLast(void)
{
	// class TがCLinkedListObjectを継承したクラスか確認
	CLLO_ASSERT(CLLO_ASSERT_EXPR, CLLO_ASSERT_MESSAGE);

	// 最後尾ポインタを返す
	return static_cast<T*>(GetLastReference());
}

//==================================================================================
// --- リストの一番先頭のオブジェクトへのポインタの参照取得処理 ---
//==================================================================================
template<class T> CLinkedListObject<T> *&CLinkedListObject<T>::GetHeadReference(void)
{
	// class TがCLinkedListObjectを継承したクラスか確認
	CLLO_ASSERT(CLLO_ASSERT_EXPR, CLLO_ASSERT_MESSAGE);

	static CLinkedListObject<T> *pHead = NULL;		// 先頭へのポインタ

	// 先頭ポインタへの参照を返す
	return pHead;
}

//==================================================================================
// --- リストの一番最後尾のオブジェクトへのポインタの参照取得処理 ---
//==================================================================================
template<class T> CLinkedListObject<T> *&CLinkedListObject<T>::GetLastReference(void)
{
	// class TがCLinkedListObjectを継承したクラスか確認
	CLLO_ASSERT(CLLO_ASSERT_EXPR, CLLO_ASSERT_MESSAGE);

	static CLinkedListObject<T> *pLast = NULL;		// 最後尾へのポインタ

	// 最後尾ポインタへの参照を返す
	return pLast;
}

//==================================================================================
// --- リストの合計数の参照取得処理 ---
//==================================================================================
template<class T> int &CLinkedListObject<T>::GetNumAllReference(void)
{
	// class TがCLinkedListObjectを継承したクラスか確認
	CLLO_ASSERT(CLLO_ASSERT_EXPR, CLLO_ASSERT_MESSAGE);

	static int nNumAll = 0;		// リストの合計数

	// リストの合計数への参照を返す
	return nNumAll;
}
#endif