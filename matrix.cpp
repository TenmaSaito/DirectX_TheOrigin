//==================================================================================
// 
// D3DXMATRIXの計算関連関数をまとめたソースファイル [matrix.cpp]
// Author : TENMA SAITO
// Date   : 2026/5/16
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "matrix.h"

//==================================================================================
// --- 位置によるマトリックス計算処理 ---
//==================================================================================
D3DXMATRIX *mtx::CalcPosition(D3DXMATRIX *pMtx, const D3DXVECTOR3 &position)
{
	// 出力先がNULLならNULLを返す
	if (pMtx == NULL) return NULL;

	D3DXMATRIX mtxTrans;		// 計算用変数

	// マトリックス計算
	D3DXMatrixTranslation(&mtxTrans,
		position.x,
		position.y,
		position.z);

	// マトリックスを掛け合わせる
	D3DXMatrixMultiply(pMtx, pMtx, &mtxTrans);

	// 計算後のマトリックスへのポインタを返す
	return pMtx;
}

//==================================================================================
// --- 角度によるマトリックス計算処理 ---
//==================================================================================
D3DXMATRIX *mtx::CalcRotation(D3DXMATRIX *pMtx, const D3DXVECTOR3 &rotation)
{
	// 出力先がNULLならNULLを返す
	if (pMtx == NULL) return NULL;

	D3DXMATRIX mtxRot;		// 計算用変数

	// マトリックス計算
	D3DXMatrixRotationYawPitchRoll(&mtxRot,
		rotation.y,
		rotation.x,
		rotation.z);

	// マトリックスを掛け合わせる
	D3DXMatrixMultiply(pMtx, pMtx, &mtxRot);

	// 計算後のマトリックスへのポインタを返す
	return pMtx;
}

//==================================================================================
// --- ワールドマトリックスの計算処理 ---
//==================================================================================
D3DXMATRIX *mtx::CalcWorld(D3DXMATRIX *pMtx, const D3DXVECTOR3 &position, const D3DXVECTOR3 &rotation)
{
	// 出力先がNULLならNULLを返す
	if (pMtx == NULL) return NULL;

	// 角度のマトリックス計算
	CalcRotation(pMtx, rotation);

	// 位置のマトリックス計算
	CalcPosition(pMtx, position);

	// 計算後のマトリックスへのポインタを返す
	return pMtx;
}

//==================================================================================
// --- 親マトリックスを持つワールドマトリックスの計算処理 ---
//==================================================================================
D3DXMATRIX *mtx::CalcWorld(D3DXMATRIX *pMtx,
	const D3DXMATRIX *pParent,
	const D3DXVECTOR3 &position,
	const D3DXVECTOR3 &rotation)
{
	// 出力先がNULLならNULLを返す
	if (pMtx == NULL) return NULL;

	// 角度のマトリックス計算
	CalcRotation(pMtx, rotation);

	// 位置のマトリックス計算
	CalcPosition(pMtx, position);

	if (pParent != NULL)
	{ // 親マトリックスへのポインタがNULLではない場合
		// 親マトリックスと掛け合わせる
		D3DXMatrixMultiply(pMtx, pMtx, pParent);
	}

	// 計算後のマトリックスへのポインタを返す
	return pMtx;
}

//==================================================================================
// --- シャドウマトリックスの作成処理 ---
//==================================================================================
D3DXMATRIX *mtx::CreateShadow(const D3DXMATRIX *pMtxWorld,
	const D3DXVECTOR3 &pos,
	const D3DXVECTOR3 &nor,
	const D3DLIGHT9 &light,
	D3DXMATRIX *pOut)
{
	// ワールドマトリックスがNULLならNULLを返す
	if (pMtxWorld == NULL) return NULL;

	// 出力先がNULLならNULLを返す
	if (pOut == NULL) return NULL;

	D3DXVECTOR4 lightPos;		// ライトの位置
	D3DXPLANE plane;			// 平面

	// ライトの方向ベクトルの逆を取得
	lightPos = D3DXVECTOR4(-light.Direction.x, -light.Direction.y, -light.Direction.z, 0.0f);

	// 平面作成
	D3DXPlaneFromPointNormal(&plane, &pos, &nor);

	// シャドウマトリックスの初期化
	D3DXMatrixIdentity(pOut);

	// シャドウマトリックスの作成
	D3DXMatrixShadow(pOut, &lightPos, &plane);
	D3DXMatrixMultiply(pOut, pMtxWorld, pOut);

	// 作成したシャドウマトリックスを返す
	return pOut;
}