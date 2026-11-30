#pragma once
#include "OBJECT.h"
#include "Matrix4x4Function.h"
#include "MakeAffineMatrixFanction.h"
#include "RotateFunction.h"
#include <cmath>

class WorldMatrixFunction {
public:

	~WorldMatrixFunction();

	// アフィン変換行列
	Matrix4x4 MakeAffineMatrix(const Vector3& scale, const Vector3& rotate, const Vector3& translate);
	Matrix3x3 MakeAffineMatrix(const Vector2& scale, const Vector2& rotate, const Vector2& translate);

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

	Matrix4x4 WorldViewPortMatrix();

private:
	Matrix4x4Function m4_;
	MakeAffineMatrixFanction make_;
	RotateFunction rotateF_;

	Matrix3x3 scaleMatrix3_;
	Matrix3x3 rotateMatrix3_;
	Matrix3x3 translateMatrix3_;

	Matrix4x4 scaleMatrix4_;
	Matrix4x4 rotateMatrix4_;
	Matrix4x4 translateMatrix4_;

	Vector3 scale_;
	Vector3 rotate_;
	Vector3 translate_;

	Matrix4x4 worldMatrixFunction_;
};