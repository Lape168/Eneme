#include "EnemyManager.h"
#include "../Enemy/NomalEnemy.h"
#include "../Enemy/SwordEnemy.h"
#include "../Enemy/MirrorEnemy.h"

void InitEnemy()
{
	InitNomalEnemy();
	InitSwordEnemy();
	InitMirrorEnemy();
}

void StartEnemy()
{

}

void LoadEnemy()
{
	// 各エネミーをロード
	LoadNomalEnemy();
	LoadSwordEnemy();
	LoadMirrorEnemy();
}

void StepEnemy()
{
	// 各エネミーをステップ
	StepNomalEnemy();
	StepSwordEnemy();
	StepMirrorEnemy();
}

void UpdateEnemy()
{
	// 各エネミーを更新
	UpdateNomalEnemy();
	UpdateSwordEnemy();
	UpdateMirrorEnemy();
}

void DrawEnemy()
{
	// 各エネミーを描画
	DrawNomalEnemy();
	DrawSwordEnemy();
	DrawMirrorEnemy();
}

void FinEnemy()
{
	// 各エネミーを終了
	FinNomalEnemy();
	FinSwordEnemy();
	FinMirrorEnemy();
}