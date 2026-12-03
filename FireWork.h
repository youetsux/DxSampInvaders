#pragma once
#include <list>

class Particle;
struct Vec2;

class FireWork
{
public:
	FireWork(const Vec2& position);
	FireWork(float x, float y);
	~FireWork();
	void Update();
	void Draw();
	void Release();
	bool IsAlive() const { return isAlive_; }
private:
	std::list<Particle*> particles_;
	bool isAlive_ = true;
};

