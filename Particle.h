#pragma once
#include "CharaBase.h"
class Particle :
    public CharaBase
{
public:
    Particle();
	Particle(const Vec2& pos);
	Particle(float x, float y);
	~Particle();
	void Update();
	void Draw();
	void Release();
private:
	unsigned int color_;//パーティクルの色
	float alpha_ = 1.0f; // 透明度（0.0f:完全透明, 1.0f:完全不透明）
	float lifeTime_ = 1.0f; // パーティクルの寿命（秒）
	Vec2 moveVec_; // 移動方向のベクトル
	void Move();
};

