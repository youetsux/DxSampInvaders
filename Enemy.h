#pragma once
#include "CharaBase.h"
#include <list>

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
	void Hit();
private:
	Vec2 startPos_;
	float moveTimer_ = 0.0f;
protected:
	void Move();
	unsigned int color_;
	int HP_;
};

