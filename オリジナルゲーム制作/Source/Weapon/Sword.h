#pragma once
#include "DxLib.h"
#include "../Collision/Collision.h"
#include "../Map/MapParameter.h"
#include "../Enemy/Enemy.Parameter.h"

#define SWORD_BOX_COLLISION_WIDTH (10)
#define SWORD_BOX_COLLISION_HEIGHT (50)
#define SWORD_BOXCOLLISION_OFFEST_X (28)
#define SWORD_BOXCOLLISION_OFFEST_Y (0)

struct SwordData
{
	bool active;
	int handle;
	float rad;
	VECTOR pos;
	VECTOR move;
	BoxCollision boxCollision;
};

void InitSword();
void LoadSword();
void CreateSword(EnemyData* sword);
void StepSword();
void UpdateSword();
void DrawSword();
void FinSword();

SwordData* GetSword();

//“–‚½‚è”»’è
void SwordHitNet(NetData* net);


