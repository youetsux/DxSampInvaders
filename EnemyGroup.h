#pragma once
#include <vector>

class Enemy;
class ArmoredEnemy;

class EnemyGroup
{
public:
	EnemyGroup();
	~EnemyGroup();
	void Update();
	void Draw();
	void Release();
	std::vector<Enemy*>& GetEnemies()
	{
		return enemies_;
	}
	std::vector<ArmoredEnemy*>& GetAmdEnemies()
	{
		return amdEnemies_;
	}
private:
	std::vector<Enemy *> enemies_;
	std::vector<ArmoredEnemy*> amdEnemies_;
};

