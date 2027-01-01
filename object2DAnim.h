//==================================================================================
// 
// 2Dオブジェクトクラスのヘッダーファイル [object2D.h]
// Author : TENMA SAITO
// Date   : 2026/5/11
// 
//==================================================================================
#ifndef _OBJECT2DANIM_H_		// インクルードガード
#define _OBJECT2DANIM_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "main.h"
#include "object.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define DEFAULT_OBJ2DANIM_PRIORITY		(3)		// オブジェクト2Dの基本優先順位

//**********************************************************************************
// *** オブジェクト2Dクラス ***
//**********************************************************************************
class CObject2DAnim : public CObject
{
public:
	CObject2DAnim(const int nPriority = DEFAULT_OBJ2DANIM_PRIORITY);
	~CObject2DAnim();

	static CObject2DAnim *Create(const D3DXVECTOR3 &pos, const int nNumUAnim, const int nNumVAnim);
	static CObject2DAnim *Create(const D3DXVECTOR3 &pos, const D3DXVECTOR3 &rot, const int nNumUAnim, const int nNumVAnim);

	HRESULT Init(void);
	HRESULT Init(const D3DXVECTOR3 &pos, const int nNumUAnim, const int nNumVAnim);
	HRESULT Init(const D3DXVECTOR3 &pos, const D3DXVECTOR3 &rot, const int nNumUAnim, const int nNumVAnim);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	bool Collsion(const TYPE type, const bool bUninit) { return false; }
	void SetPosition(const D3DXVECTOR3 &position);
	D3DXVECTOR3 GetPosition(void) const { return m_pos; }
	void SetRotation(const D3DXVECTOR3 &rotation);
	D3DXVECTOR3 GetRotation(void) const { return m_rot; }
	void SetPositionAndRotation(const D3DXVECTOR3 &position, const D3DXVECTOR3 &rotation);
	void SetSize(const D3DXVECTOR2 &size);
	D3DXVECTOR2 GetSize(void) const { return m_size; }
	void SetColor(const D3DXCOLOR &col);
	D3DXCOLOR GetColor(void) const { return m_col; }
	void SetNumUAnim(const int nNumUAnim);
	int GetNumUAnim(void) const { return m_nNumUAnim; }
	void SetNumVAnim(const int nNumVAnim);
	int GetNumVAnim(void) const { return m_nNumVAnim; }
	void SetNumUVAnim(const int nNumUAnim, const int nNumVAnim);
	int GetNumUVAnim(void) const { return m_nNumUAnim * m_nNumVAnim; }
	void SetPatternAnim(const int nPatternAnim);
	int GetPatternAnim(void) const { return m_nPatternAnim; }
	void BindTexture(const LPDIRECT3DTEXTURE9 pTexture) { m_pTexture = pTexture; }

private:
	LPDIRECT3DVERTEXBUFFER9 m_pVtxBuff;			// 頂点バッファへのポインタ
	LPDIRECT3DTEXTURE9 m_pTexture;				// テクスチャへのポインタ
	D3DXVECTOR3 m_pos;		// オブジェクトの位置
	D3DXVECTOR3 m_rot;		// オブジェクトの角度
	D3DXVECTOR2 m_size;		// オブジェクトのサイズ
	D3DXVECTOR2 m_uvSize;	// UV座標の1アニメーション当たりのサイズ
	D3DXCOLOR m_col;		// オブジェクトの色
	float m_fLength;		// 対角線の長さ
	float m_fAngle;			// 対角線の角度
	int m_nPatternAnim;		// アニメーションNo
	int m_nNumUAnim;		// U座標のアニメーション数
	int m_nNumVAnim;		// V座標のアニメーション数
};
#endif