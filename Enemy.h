#pragma once
#include "CharaBase.h"

class Enemy :
    public CharaBase
{
public:
	Enemy();
	Enemy(const Vec2& pos);
	~Enemy();
	void Update();
	void Draw();
	void Release();
private:
	void Move();
	unsigned int color_;//プレイヤーの色
	Vec2 startPos_;
	float moveTimer_ = 0.0f;

};

