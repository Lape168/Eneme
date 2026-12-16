#include "Sword.h"
#include "DxLib.h"
#include "../Enemy/SwordEnemy.h"
#include "../Map/Net.h"
#include <math.h>

SwordData g_SwordData = { 0 };
EnemyData* g_SwordEnemy = nullptr;

void InitSword()
{
	g_SwordData.active = false;

	g_SwordData.pos.x = 0;
	g_SwordData.pos.y = 0;
	g_SwordData.move.x = 0;
	g_SwordData.move.y = 0;
}

void LoadSword()
{
	g_SwordData.handle = LoadGraph("Data/Wepon/Sword.png");
}

void CreateSword(EnemyData* sword)
{
	g_SwordEnemy = sword;
	g_SwordData.active = true;

	g_SwordData.boxCollision.width = SWORD_BOX_COLLISION_WIDTH;
	g_SwordData.boxCollision.height = SWORD_BOX_COLLISION_HEIGHT;
}


void StepSword()
{
	if (g_SwordEnemy == nullptr) return;

	g_SwordData.pos.x = g_SwordEnemy->pos.x + 2 + cosf(g_SwordData.rad) * 30.0f;
	g_SwordData.pos.y = g_SwordEnemy->pos.y + 15 + sinf(g_SwordData.rad) * 30.0f;
}

void UpdateSword()
{
	if (g_SwordEnemy == nullptr) return;
	if (!g_SwordData.active) return;

	// ˆÚ“®ˆ—
	g_SwordData.pos.x += g_SwordData.move.x;
	g_SwordData.pos.y += g_SwordData.move.y;

	if (!g_SwordEnemy->frozen)
	{
		g_SwordData.rad += 0.2;
	}
}

void DrawSword()
{
	if (!g_SwordData.active) return;

	DrawRotaGraph(g_SwordData.pos.x + SWORD_BOXCOLLISION_OFFEST_X, g_SwordData.pos.y + SWORD_BOXCOLLISION_OFFEST_Y, 1.0, g_SwordData.rad, g_SwordData.handle, TRUE);
}

void FinSword()
{

}

SwordData* GetSword()
{
	return &g_SwordData;
}

void SwordHitNet(NetData* net)
{
	net->active = false;
}
