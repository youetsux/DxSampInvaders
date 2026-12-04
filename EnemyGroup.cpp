#include "EnemyGroup.h"
#include "Vec2.h"
#include "Enemy.h"
#include <vector>
#include "FireWork.h"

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
			enemies_.push_back(
				new Enemy(Vec2(ENEMY_START_POS.x + i * ENEMY_SPACING_X,
				               ENEMY_START_POS.y + j * ENEMY_SPACING_X))
			);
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
				fireWorks_.push_back(new FireWork(itr->GetPos()));
				delete itr;
				itr = nullptr;
			}
		}
	}

	for (auto& itr : fireWorks_)
	{
		if (itr != nullptr) {
			if (itr->IsAlive() == true) {
				itr->Update();
			}
		}
	}
}

void EnemyGroup::Draw()
{
	for (auto itr : enemies_)
	{
		if (itr != nullptr) {
			if (itr->IsAlive() == true) {
				itr->Draw();
			}
		}
	}

	for (auto& itr : fireWorks_)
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
	enemies_.clear();//vectorÇÃíÜêgÇãÛÇ…Ç∑ÇÈ
}
