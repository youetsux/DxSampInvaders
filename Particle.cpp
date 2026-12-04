#include "Particle.h"
#include <DxLib.h>
#include "globals.h"
#include <cmath>

namespace 
{
	const float PARTICLE_SPEED = 2.0f; // パーティクルの移動速度
	const float PARTICLE_LIFETIME = 1.5f; // パーティクルの寿命（秒）
	const float PARTICLE_SIZE = 4.0f; // パーティクルのサイズ	
	const float MIN_SPEED = 1.5f;
	const float MAX_SPEED = 3.1f;
}

Particle::Particle()
	:CharaBase()
{
	color_ = GetColor(GetRand(255), GetRand(255), GetRand(255)); // 白色
	speed_ = MIN_SPEED;
	lifeTime_ = PARTICLE_LIFETIME;
	alpha_ = 1.0f;
	float angle = GetRand(360) * 3.14159f / 180.0f; // ランダムな角度をラジアンに変換
	moveVec_ = Vec2(speed_ * cosf(angle), speed_ * sinf(angle)); // ランダムな方向に移動
	isAlive_ = true;
}

Particle::Particle(const Vec2& pos)
	:CharaBase()
{
	pos_ = pos;
	int colorType = GetRand(9);

	if (colorType < 5)
	{
		color_ = GetColor(255, 224, 80);  // 黄色：50%
	}
	else if (colorType < 8)
	{
		color_ = GetColor(255, 240, 180); // 白っぽい黄色：30%
	}
	else
	{
		color_ = GetColor(255, 152, 50);  // オレンジ：20%
	}
	speed_ = MIN_SPEED + static_cast<float>(GetRand(1000)) / 1000.0f * (MAX_SPEED - MIN_SPEED);
	lifeTime_ = PARTICLE_LIFETIME;
	alpha_ = 1.0f;
	float angle = GetRand(360) * 3.14159f / 180.0f; // ランダムな角度をラジアンに変換
	moveVec_ = Vec2(speed_ * cosf(angle), speed_ * sinf(angle)); // ランダムな方向に移動
	isAlive_ = true;
}

Particle::Particle(float x, float y)
	:CharaBase()
{
	pos_ = Vec2(x, y);
	color_ = GetColor(234, 85, 6);
	speed_ = MIN_SPEED + static_cast<float>(GetRand(1000)) / 1000.0f * (MAX_SPEED - MIN_SPEED);
	lifeTime_ = PARTICLE_LIFETIME;
	alpha_ = 1.0f;
	float angle = GetRand(360) * 3.14159f / 180.0f; // ランダムな角度をラジアンに変換
	moveVec_ = Vec2(speed_ * cosf(angle), speed_ * sinf(angle)); // ランダムな方向に移動
	isAlive_ = true;
}

Particle::~Particle()
{}

void Particle::Update()
{
	Move();
}

void Particle::Draw()
{
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(alpha_ * 255));
	DrawBox((int)pos_.x, (int)pos_.y,
		(int)(pos_.x + PARTICLE_SIZE), (int)(pos_.y + PARTICLE_SIZE),
		color_, TRUE);

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void Particle::Release()
{}

void Particle::Move()
{
	if (lifeTime_ > 0.0f)
	{
		pos_ = pos_.AddVec(moveVec_); // 上方向に移動
		lifeTime_ -= gDeltaTime;
		alpha_ = lifeTime_ / PARTICLE_LIFETIME; // 寿命に応じて透明度を変化させる
	}
	else
	{
		Dead();
		lifeTime_ = 0.0f;
		alpha_ = 0.0f;
	}
}
