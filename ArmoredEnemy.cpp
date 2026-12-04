#include "ArmoredEnemy.h"
#include <DirectXMath.h>
#include <DxLib.h>

namespace {
    const int DEFAULT_HP = 10;
}

ArmoredEnemy::ArmoredEnemy()
	:Enemy()
{
    HP_ = DEFAULT_HP;
    color_ = GetColor(255, 255, 255);
}

ArmoredEnemy::ArmoredEnemy(Vec2 pos)
    :Enemy(pos)
{
    pos_ = pos;
    HP_ = DEFAULT_HP;
    color_ = GetColor(255, 255, 255);
}

ArmoredEnemy::ArmoredEnemy(float x, float y)
    :Enemy({x,y})
{
    pos_ = Vec2{ x, y };
    HP_ = DEFAULT_HP;
    color_ = GetColor(255, 255, 255);
}

ArmoredEnemy::~ArmoredEnemy()
{}

void ArmoredEnemy::Update()
{
    Move();
    // ê¬(2/3)Ç©ÇÁê‘(0)Ç÷ïœâª
    float hue = (2.0f / 3.0f) * (HP_ - 1.0) / 9.0f;

    DirectX::XMVECTOR hsv =
        DirectX::XMVectorSet(hue, 1.0f, 1.0f, 1.0f);

    DirectX::XMVECTOR rgb =
        DirectX::XMColorHSVToRGB(hsv);

    DirectX::XMFLOAT3 color;
    DirectX::XMStoreFloat3(&color, rgb);

    color_ = GetColor(
        (int)(color.x * 255),
        (int)(color.y * 255),
        (int)(color.z * 255));
}

void ArmoredEnemy::Draw()
{
	if (isAlive_) {
		DrawBox((int)pos_.x, (int)pos_.y,
			(int)pos_.x + width_, (int)pos_.y + height_,
			color_, TRUE);
	}
}

void ArmoredEnemy::Release()
{}
