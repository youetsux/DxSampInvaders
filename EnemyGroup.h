#pragma once
#include <vector>

class Enemy;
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
private:
	std::vector<Enemy *> enemies_;
};

