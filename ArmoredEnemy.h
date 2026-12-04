#pragma once
#include "Enemy.h"
#include "Vec2.h"
class ArmoredEnemy :
    public Enemy
{
public:
    	ArmoredEnemy();
        ArmoredEnemy(Vec2 pos);
        ArmoredEnemy(float x, float y);
        ~ArmoredEnemy();
        void Update();
        void Draw();
		void Release();
private:
};

