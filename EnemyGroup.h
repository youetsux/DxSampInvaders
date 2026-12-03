#pragma once
#include <vector>
#include <list>

class Enemy;
class FireWork;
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
	std::list<FireWork*> fireWorks_;
};

