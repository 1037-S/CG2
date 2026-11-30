#pragma once
#include "OBJECT.h"
#include "Matrix4x4Function.h"
#include "MakeAffineMatrixFanction.h"
#include "WorldMatrixFunction.h"
#include "RotateFunction.h"

#include "Input.h"

class DebugCamera
{
public:


	void Initialize(Input* input);

	void Update();


	const Matrix4x4& GetViewProjectionMatrix() const { return viewProjectionMatrix_; }
private:
	Input* input_ = nullptr;

	Matrix4x4Function matrix4_;
	MakeAffineMatrixFanction MM_;
	WorldMatrixFunction worldMatrixF_;
	RotateFunction rotateF_;
	

	
	Matrix4x4 matRot_ ;
	Matrix4x4 matTranslation_ ;

	Vector3 rotation_ = { 0,0,0 };
	Vector3 translation_ = {0,0,-10};

	Matrix4x4 cameraMatrix_;
	Matrix4x4 worldMatrix_;
	Matrix4x4 viewMatrix_;
	Matrix4x4 projectionMatrix_;

	Matrix4x4 viewProjectionMatrix_;
	Matrix4x4 viewPortMatrix_;

	Vector3 cameraTranslate_{ 0.0f, 1.9f, -6.49f };
	Vector3 cameraRotate_{ 0.26f, 0.0f, 0.0f };
};

