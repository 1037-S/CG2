#pragma once
#include "OBJECT.h"

//struct Vector3 {
//	float x;	// 横
//	float y;	// 縦
//	float z;	// 前後
//
//	Vector3 operator+(Vector3 obj) {
//		Vector3 result;
//
//		result.x = x + obj.x;
//		result.y = y + obj.y;
//		result.z = z + obj.z;
//		return result;
//	}
//	Vector3 operator-(Vector3 obj) {
//		Vector3 result;
//
//		result.x = x - obj.x;
//		result.y = y - obj.y;
//		result.z = z - obj.z;
//		return result;
//	}
//};


class Vector3Function {
public:

	~Vector3Function();

	// 加算
	Vector3 Add(const Vector3& v1, const Vector3& v2);
	// 減算
	Vector3 Subtract(const Vector3& v1, const Vector3& v2);
	// スカラー倍
	Vector3 Multiply(float scalar, const Vector3& v);
	// 内積
	float Dot(const Vector3& v1, const Vector3& v2);
	// 長さ(ノルム)
	float Length(const Vector3& v);
	// 正規化
	Vector3 Normalize(const Vector3& v);
	// クロス積(外積)(ベクトル積とも呼ばれる)
	Vector3 Closs(const Vector3& v1, const Vector3& v2);

private:
	
};