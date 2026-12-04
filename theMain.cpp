#include "DxLib.h"
#include "globals.h"
#include "input.h"
#include "Player.h"
#include "Enemy.h"
#include "Beam.h"
#include <vector>
#include "EnemyGroup.h"
#include "ArmoredEnemy.h"

namespace
{
	const int BGCOLOR[3] = { 0, 0, 0 }; // 背景色{ 255, 250, 205 }; // 背景色
	int crrTime;
	int prevTime;
	Player* player = nullptr;
	//Enemy* enemy = nullptr;
	//std::vector<Enemy*> enemies;
	EnemyGroup* enemyGroup = nullptr;
}

//関数のプロトタイプ宣言
void Init();  //Initialize
void Update();
void Draw();
void Release();
void MyGame();
bool IsHitRect(const Vec2& pos1, int width1, int height1,
	const Vec2& pos2, int width2, int height2);
bool PlayerBeamVSEnemies();//複数の敵に対応
//bool PlayerBeamVSEnemy();



float gDeltaTime = 0.0f; // フレーム間の時間差

bool IsHitRect(const Vec2& pos1, int width1, int height1,
	const Vec2& pos2, int width2, int height2)
{
	struct Rect
	{
		float left;
		float top;
		float right;
		float bottom;
	};
	Rect A{
		pos1.x,
		pos1.y,
		pos1.x + width1,
		pos1.y + height1
	};
	Rect B{
		pos2.x,
		pos2.y,
		pos2.x + width2,
		pos2.y + height2
	};

	//if (B.left <= A.right && B.right >= A.left && B.top <= A.bottom && B.bottom >= A.top)
	//{
	//	return true;
	//}

	bool hit[4] = { false,false,false,false };
	//①Bの左より、Aの右が大きい＝ぶつかってる。
	if (B.left <= A.right)
	{
		hit[0] = true;
	}
	//②Bの右より、Aの左が小さい＝ぶつかってる。
	if (B.right >= A.left)
	{
		hit[1] = true;
	}
	//③Bの上より、Aの下が大きい＝ぶつかってる
	if (B.top <= A.bottom)
	{
		hit[2] = true;
	}
	//④Bの下より、Aの上が小さい＝ぶつかってる
	if (B.bottom >= A.top)
	{
		hit[3] = true;
	}
	if (hit[0] && hit[1] && hit[2] && hit[3])
		return true;
	else
		return false;
}
bool PlayerBeamVSEnemies()
{
	if (player == nullptr)
		return false;
	//if (enemies.size() == 0)
	//	return false;
	if (enemyGroup == nullptr)
		return false;

	std::vector<Enemy*>& enemies = enemyGroup->GetEnemies();
	std::vector<Beam*>& beams = player->GetBeams();
	std::vector<ArmoredEnemy*> amdEnemies = enemyGroup->GetAmdEnemies();
	for (int i = 0; i < enemies.size(); i++)
	{
		//今見てる敵はenemies[i]
		if (enemies[i] == nullptr)
			continue;
		Vec2 enemyPos = enemies[i]->GetPos();
		int enemyWidth = enemies[i]->GetWidth();
		int enemyHeight = enemies[i]->GetHeight();
		for (int j = 0; j < beams.size(); j++)
		{
			if (beams[j] == nullptr)
				continue;
			//今見てるビームはbeams[j]
			Vec2 beamPos = beams[j]->GetPos();
			int  beamWidth = beams[j]->GetWidth();
			int  beamHeight = beams[j]->GetHeight();

			if (IsHitRect(enemyPos, enemyWidth, enemyHeight,
				beamPos, beamWidth, beamHeight) == true)
			{
				beams[j]->Dead();
				enemies[i]->Hit();
				return  true;
			}
		}
	}

	for (int i = 0; i < amdEnemies.size(); i++)
	{
		//今見てる敵はenemies[i]
		if (amdEnemies[i] == nullptr)
			continue;
		Vec2 enemyPos = amdEnemies[i]->GetPos();
		int enemyWidth = amdEnemies[i]->GetWidth();
		int enemyHeight = amdEnemies[i]->GetHeight();
		for (int j = 0; j < beams.size(); j++)
		{
			if (beams[j] == nullptr)
				continue;
			//今見てるビームはbeams[j]
			Vec2 beamPos = beams[j]->GetPos();
			int  beamWidth = beams[j]->GetWidth();
			int  beamHeight = beams[j]->GetHeight();

			if (IsHitRect(enemyPos, enemyWidth, enemyHeight,
				beamPos, beamWidth, beamHeight) == true)
			{
				beams[j]->Dead();
				amdEnemies[i]->Hit();
				return  true;
			}
		}
	}

	return false;
}

//bool PlayerBeamVSEnemy()
//{
//	if (player == nullptr || enemy == nullptr)
//		return false;
//	std::array<Beam*, 10>& beams = player->GetBeams();
//	//auto& beams = player->GetBeams();
//	Vec2 enemyPos = enemy->GetPos();
//	int enemyWidth = enemy->GetWidth();
//	int enemyHeight = enemy->GetHeight();
//
//	for (auto itr : beams)
//	{
//		if (itr == nullptr)
//			continue;
//		Vec2 beamPos = itr->GetPos();
//	
//		if (IsHitRect(enemyPos, enemyWidth, enemyHeight, 
//			          itr->GetPos(), itr->GetWidth(), itr->GetHeight()))
//		{
//			enemy->Dead();
//			itr->Dead();
//			return true;
//		}
//	}
//	return false;
//}

void DxInit()
{
	ChangeWindowMode(true);
	SetWindowSizeChangeEnableFlag(false, false);
	SetMainWindowText("TITLE");
	SetGraphMode(WIN_WIDTH, WIN_HEIGHT, 32);
	SetWindowSizeExtendRate(1.0);
	SetBackgroundColor(BGCOLOR[0], BGCOLOR[1], BGCOLOR[2]);

	// ＤＸライブラリ初期化処理
	if (DxLib_Init() == -1)
	{
		DxLib_End();
	}

	SetDrawScreen(DX_SCREEN_BACK);
}

void Init()
{
	player = new Player();
	//enemy = new Enemy();
	enemyGroup = new EnemyGroup();//敵のグループを生成
}

void MyGame()
{
	//DrawFormatString(100, 100, GetColor(0, 0, 0), "ウィンドウのテスト");
	//static int timer = 0;
	//timer++;
	//DrawFormatString(100, 150, GetColor(0, 0, 0), "%010d", timer);
	Update();
	Draw();
}

void Update()
{
	if (player)
		player->Update();
	//if(enemy)
	//	enemy->Update();
	//for (int i = 0; i < enemies.size(); i++)
	//{
	//	if (enemies[i] != nullptr)
	//		enemies[i]->Update();
	//}
	if (enemyGroup)
		enemyGroup->Update();

	PlayerBeamVSEnemies();
	//PlayerBeamVSEnemy();
	//if (enemy) {
	//	if (enemy->IsAlive() == false) {
	//		delete enemy;
	//		enemy = nullptr;
	//	}
	//}
	//for (int i = 0; i < enemies.size(); i++)
	//{
	//	if (enemies[i] != nullptr) {
	//		if (enemies[i]->IsAlive() == false) {
	//			delete enemies[i];
	//			enemies[i] = nullptr;
	//			break;
	//		}
	//	}
	//}
}

void Draw()
{
	if (player)
		player->Draw();
	//if(enemy)
	//	enemy->Draw();
	//for (int i = 0; i < enemies.size(); i++)
	//{
	//	if (enemies[i] != nullptr)
	//		enemies[i]->Draw();
	//}
	if (enemyGroup)
		enemyGroup->Draw();
}


void Release()
{}

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow)
{
	DxInit();//DXライブラリ初期化処理
	crrTime = GetNowCount();
	prevTime = GetNowCount();

	Init(); //初期化処理

	while (true)
	{

		ClearDrawScreen();
		Input::KeyStateUpdate(); // キー入力の状態を更新

		crrTime = GetNowCount(); // 現在の時間を取得
		// 前回の時間との差分を計算
		float deltaTime = (crrTime - prevTime) / 1000.0f; // 秒単位に変換
		gDeltaTime = deltaTime; // グローバル変数に保存

		//ここにやりたい処理を書く
		MyGame(); //MyGame=Update+Draw
	
		ScreenFlip();
		WaitTimer(16);

		prevTime = crrTime; // 現在の時間を前回の時間として保存

		if (ProcessMessage() == -1)
			break;
		if (CheckHitKey(KEY_INPUT_ESCAPE) == 1)
			break;
	}

	Release(); //解放処理
	DxLib_End();
	return 0;
}