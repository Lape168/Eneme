#pragma once
#include "DxLib.h"
#include "../Collision/Collision.h"

struct SwordData
{
	bool active;
	int handle;
	float rote;
	VECTOR pos;
	VECTOR move;
	BoxCollision boxCollision;
};

void InitSword();
void LoadSword();
void StartSword();
void StepSword();
void UpdateSword();
void DrawSword();
void FinSword();

SwordData* GetSword();

//“–‚½‚è”»’è


