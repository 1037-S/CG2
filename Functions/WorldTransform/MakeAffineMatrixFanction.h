#pragma once
#include "OBJECT.h"
#include "Matrix4x4Function.h"

class MakeAffineMatrixFanction {
public:

	// 平行移動行列
	Matrix4x4 MakeTransLateMatrix(const Vector3& transLate);

	// 2次元平行移動行列
	Matrix3x3 MakeTransLateMatrix(const Vector2& transLate);

	// 拡大縮小行列
	Matrix4x4 MakeScaleMatrix(const Vector3& scale);

	Matrix3x3 MakeScaleMatrix(const Vector2& scale);

	// 座標変換
	Vector3 Transform(const Vector3& vector, const Matrix4x4& matrix);

	Vector2 Transform(const Vector2& vecter, const Matrix3x3& matrix);


private:
	Vector3 translate_;
	Vector3 scale_;
	Vector3 point_;
	Matrix4x4 transformMatrix_;

	Matrix4x4 translateMatrix_;
	Matrix4x4 scaleMatrix_;
	Vector3 transformed_;

	
};
