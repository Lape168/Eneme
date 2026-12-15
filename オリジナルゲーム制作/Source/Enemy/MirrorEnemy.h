#pragma once
#include "../Map/MapChip.h"
#include "../Collision/Collision.h"
#include "Enemy.Parameter.h"

// 敵のサイズ
#define MIRROR_ENEMY_WIDTH	(72.0f)
#define MIRROR_ENEMY_HEIGHT	(72.0f)
#define MIRROR_ENEMY_RADIUS	(36.0f)

// 矩形判定のサイズ
constexpr auto MIRROR_ENEMY_BOX_COLLISION_WIDTH = (45);
constexpr auto MIRROR_ENEMY_BOX_COLLISION_HEIGHT = (50);

void InitMirrorEnemy();
void CreateMirrorEnemy(VECTOR pos);
void LoadMirrorEnemy();
void StepMirrorEnemy();
void UpdateMirrorEnemy();
void DrawMirrorEnemy();
void FinMirrorEnemy();

EnemyData* GetMirrorEnemy();

// 当たり判定
void MirrorEnemyHitNormalBlockX(MapChipData mapChipData);
void MirrorEnemyHitNormalBlockY(MapChipData mapChipData);

void MirrorEnemyHitNetX(MapChipData mapChipData);
void MirrorEnemyHitNetY(MapChipData mapChipData);


void BulletHitMirrorEnemy();