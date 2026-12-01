#pragma once
#include "CharaBase.h"
#include <array>

const int BEAM_MAX = 10;
class Beam;

class Player :
    public CharaBase
{
public:
	Player();
	~Player();
	void Update();
	void Draw();
	void Release();
	std::array<Beam*, BEAM_MAX>& GetBeams()
	{ return beams_; }
private:
	void Move();
	unsigned int color_;//プレイヤーの色
	std::array<Beam*, BEAM_MAX> beams_;
	//Beam* beams_[10];といっしょ
	
};

