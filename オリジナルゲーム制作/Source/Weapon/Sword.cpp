#include "Sword.h"
#include "DxLib.h"
#include "../Enemy/SwordEnemy.h"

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

}


void StepSword()
{

}

void UpdateSword()
{

}

void DrawSword()
{

}

void FinSword()
{

}
