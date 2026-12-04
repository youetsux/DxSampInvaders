#include "FireWork.h"
#include "Particle.h"
#include "Vec2.h"

namespace {
	const int MAX_PARTICLES = 128;

}



FireWork::FireWork(const Vec2& position)
{
	isAlive_ = true;
	for (int i = 0; i < MAX_PARTICLES; i++)
	{
		particles_.push_back(new Particle(position));
	}
}

FireWork::FireWork(float x, float y)
{
	isAlive_ = true;
	for (int i = 0; i < MAX_PARTICLES; i++)
	{
		particles_.push_back(new Particle(Vec2(x, y)));
	}
}

FireWork::~FireWork()
{
	Release();
}

void FireWork::Update()
{
	for (auto& itr : particles_)
	{
		if (itr != nullptr) {
			if (itr->IsAlive() == true) {
				itr->Update();
			}
		}
	}

	for (auto itr = particles_.begin(); itr != particles_.end(); itr++)
	{
		if (*itr != nullptr) {
			if ((*itr)->IsAlive() == false) {
				delete* itr;
				*itr = nullptr;
			}
		}
	}

	if (particles_.size() == 0)
		isAlive_ = false;
}

void FireWork::Draw()
{
	for (auto& itr : particles_)
	{
		if (itr != nullptr) {
			if (itr->IsAlive() == true) {
				itr->Draw();
			}
		}
	}
}

void FireWork::Release()
{
	for (auto& itr : particles_)
	{
		if (itr != nullptr) {
			itr->Release();
			delete itr;
			itr = nullptr;
		}
	}
	particles_.clear();
}
