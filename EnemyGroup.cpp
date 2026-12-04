#include "EnemyGroup.h"
#include "Vec2.h"
#include "Enemy.h"
#include <vector>
#include "ArmoredEnemy.h"

namespace {
	const int ENEMY_ROWS = 10;
	const int ENEMY_COLS = 15;
	const int ENEMY_SPACING_X = 40;
	const int ENEMY_SIZE = 32;
	const Vec2 ENEMY_START_POS = Vec2(220.0f, 100.0f);
}


EnemyGroup::EnemyGroup()
{
	for (int j = 0; j < ENEMY_ROWS; j++) {
		for (int i = 0; i < ENEMY_COLS; i++) {
			if (j == 0)
			{
				amdEnemies_.push_back(
					new ArmoredEnemy(Vec2(ENEMY_START_POS.x + i * ENEMY_SPACING_X,
						ENEMY_START_POS.y + j * ENEMY_SPACING_X)));
			}
			else
			{
				enemies_.push_back(
					new Enemy(Vec2(ENEMY_START_POS.x + i * ENEMY_SPACING_X,
						ENEMY_START_POS.y + j * ENEMY_SPACING_X)));
			}
		}
	}
}

EnemyGroup::~EnemyGroup()
{}

void EnemyGroup::Update()
{
	for (auto& itr : enemies_)
	{
		if (itr != nullptr) {
			if (itr->IsAlive() == true) {
				itr->Update();
			}
		}
	}

	for (auto& itr : enemies_)
	{
		if (itr != nullptr) {
			if (itr->IsAlive() == false) {
				delete itr;
				itr = nullptr;
			}
		}
	}

	//ArmoredEnemy‚Ì•ª
	for (auto& itr : amdEnemies_)
	{
		if (itr != nullptr) {
			if (itr->IsAlive() == true) {
				itr->Update();
			}
		}
	}

	for (auto& itr : amdEnemies_)
	{
		if (itr != nullptr) {
			if (itr->IsAlive() == false) {
				delete itr;
				itr = nullptr;
			}
		}
	}
}

void EnemyGroup::Draw()
{
	for (auto& itr : enemies_)
	{
		if (itr != nullptr) {
			if (itr->IsAlive() == true) {
				itr->Draw();
			}
		}
	}

	//ArmoredEnemy‚Ì•ª
	for (auto& itr : amdEnemies_)
	{
		if (itr != nullptr) {
			if (itr->IsAlive() == true) {
				itr->Draw();
			}
		}
	}
}

void EnemyGroup::Release()
{
	for (auto& itr : enemies_)
	{
		if (itr != nullptr) {
			delete itr;
			itr = nullptr;
		}
	}
	enemies_.clear();//vector‚Ì’†g‚ğ‹ó‚É‚·‚é
	//
	for (auto& itr : amdEnemies_)
	{
		if (itr != nullptr) {
			delete itr;
			itr = nullptr;
		}
	}
	amdEnemies_.clear();//vector‚Ì’†g‚ğ‹ó‚É‚·‚é
}
