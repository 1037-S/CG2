#pragma once
#include "OBJECT.h"

class Matrix4x4Function
{	
public:
	// 行列の加法
	Matrix4x4 Add(const Matrix4x4& m1, const Matrix4x4& m2);
	// 行列の減法
	Matrix4x4 Subtract(const Matrix4x4& m1, const Matrix4x4& m2);
	// 行列の積
	Matrix4x4 Multiply(const Matrix4x4& m1, const Matrix4x4& m2);
	// 逆行列
	Matrix4x4 Inverse(const Matrix4x4& m);
	// 転置行列
	Matrix4x4 Transpose(const Matrix4x4& m);
	// 単位行列の作成
	Matrix4x4 MakeIdentity4x4();
	// 透視投影行列
	Matrix4x4 MakePerspectiveFovMatrix(
		float fovY, float aspectRatio,
		float nearClip, float farClip);
	// 正射影行列
	Matrix4x4 MakeOrthographicMatrix(
		float left, float top,
		float right, float bottom,
		float nearClip, float farClip);
	// ビューポート行列
	Matrix4x4 MakeViewportMatrix(
		float left, float top,
		float width, float height,
		float minDepth, float maxDepth);



private:
	
};

