#include "Sword.h"
#include "DxLib.h"
#include "../Enemy/SwordEnemy.h"

#define SWORD_BOX_COLLISION_WIDTH (5)
#define SWORD_BOX_COLLISION_HEIGHT (40)

SwordData g_SwordData = { 0 };

void InitSword()
{
	g_SwordData.pos.x = 0;
	g_SwordData.pos.y = 0;
	g_SwordData.move.x = 0;
	g_SwordData.move.y = 0;
}

void LoadSword()
{
	g_SwordData.handle = LoadGraph("Data/Wepon/Sword.png");
}

void StartSword()
{
	g_SwordData.boxCollision.width = SWORD_BOX_COLLISION_WIDTH;
	g_SwordData.boxCollision.height = SWORD_BOX_COLLISION_HEIGHT;
}


void StepSword()
{
	SwordEnemyData* sword = GetSwordEnemy();

	g_SwordData.pos.x = sword->pos.x + 30;
	g_SwordData.pos.y = sword->pos.y + 15;
}

void UpdateSword()
{

	// ˆÚ“®ˆ—
	g_SwordData.pos.x += g_SwordData.move.x;
	g_SwordData.pos.y += g_SwordData.move.y;

	SwordEnemyData* sword = GetSwordEnemy();

	if (!sword->frozen)
	{
		g_SwordData.rote += 0.07;
	}
}

void DrawSword()
{
	DrawRotaGraph(g_SwordData.pos.x, g_SwordData.pos.y, 1.2, g_SwordData.rote, g_SwordData.handle, TRUE);
}

void FinSword()
{

}

SwordData* GetSword()
{
	return &g_SwordData;
}
