#include "Enemy.h"
#include <DxLib.h>
#include "globals.h"
#include <cmath>
namespace {
	const unsigned int ENEMY_COLOR = GetColor(234, 85, 6);
	const float CENTER_X = WIN_WIDTH / 2.0f;
	const float TOP_Y = 50.0f;
	const float ENEMY_SPEED = 3.0f; // enemyの移動速度
	const int ENEMY_WIDTH = 32; // enemyの幅
	const int ENEMY_HEIGHT = 32; // enemyの高さ
	//Beam* beam = nullptr;
}

Enemy::Enemy()
	:CharaBase()
{
	pos_ = Vec2(CENTER_X, TOP_Y);//ｘ：画面の中央、ｙ：地面の高さ
	speed_ = ENEMY_SPEED;//enemyの移動速度
	width_ = ENEMY_WIDTH;//enemyの幅
	height_ = ENEMY_HEIGHT;//enemyの高さ
	dir_ = DIR::NONE;
	imageHandle_ = -1;//画像ハンドルの初期化（今回は使わない）
	color_ = ENEMY_COLOR;
	HP_ = 1; // 初期HPを設定	
}

Enemy::Enemy(const Vec2& pos)
	:CharaBase()
{
	pos_ = pos;//ｘ：画面の中央、ｙ：地面の高さ
	speed_ = ENEMY_SPEED;//enemyの移動速度
	width_ = ENEMY_WIDTH;//enemyの幅
	height_ = ENEMY_HEIGHT;//enemyの高さ
	dir_ = DIR::NONE;
	imageHandle_ = -1;//画像ハンドルの初期化（今回は使わない）
	color_ = ENEMY_COLOR;
	startPos_ = pos;
	HP_ = 1; // 初期HPを設定
}

Enemy::~Enemy(){}
void Enemy::Update()
{
	Move();
}

void Enemy::Draw()
{
	DrawBox((int)pos_.x, (int)pos_.y,
		(int)pos_.x + width_, (int)pos_.y + height_,
		color_, TRUE);

}

void Enemy::Release(){}
void Enemy::Hit()
{
	HP_--;
	if (HP_ <= 0) {
		// 敵が倒されたときの処理
		Dead();
	}
}
void Enemy::Move()
{
	moveTimer_ += 0.02f;

	pos_.x = startPos_.x + 200.0f * sin(moveTimer_);
}
