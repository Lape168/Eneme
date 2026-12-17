#include "DxLib.h"
#include "../../Scene/SceneManager.h"
#include "../../Map/MapManager.h"
#include "../../Player/Player.h"
#include "../../Camera/Camera.h"
#include "../../Collision/Collision.h"
#include "../../Bullet/BulletManager.h"
#include "../../Enemy/EnemyManager.h"
#include "../../Weapon/Sword.h"
#include "../../Sound/SoundManager.h"
#include "../../BackGround/BackGround.h"


void InitPlayScene()
{
	//背景初期化
	InitBackGround();

	// プレイヤー初期化
	InitPlayer();

	// マップ初期化
	InitMap();

	//弾の初期化
	InitBullet();

	//敵を初期化
	InitEnemy();

	//剣を初期化
	InitSword();
	
	// カメラ初期化
	InitCamera();
}

void LoadPlayScene()
{
	//背景ロード
	LoadBackGround("Data/BackGround/BackGround.png", BACK_GROUND_LAYER_1);

	// プレイヤーロード
	LoadPlayer();

	// マップをロード
	LoadMap();

	//弾をロード
	LoadBullet();

	//剣をロード
	LoadSword();

	//敵をロード
	LoadEnemy();
}

void StartPlayScene()
{
	// プレイヤー開始
	StartPlayer();

	// マップを開始
	StartMap();

	//敵を開始
	StartEnemy();

	//BGM再生
	PlayBGM(BGM_PLAY);
}

void StepPlayScene()
{
	//背景ステップ
	StepBackGround();

	// プレイヤーステップ
	StepPlayer();

	// カメラステップ
	StepCamera();

	//弾ステップ
	StepBullet();

	//剣ステップ
	StepSword();

	//敵ステップ
	StepEnemy();
}

void UpdatePlayScene()
{
	//背景更新
	UpdateBackGround();

	// プレイヤー更新
	UpdatePlayer();
	// プレイヤーとマップの当たり判定
	ChceckMapPlayerCollision();
	
	//弾を更新
	UpdateBullet();

	//敵を更新
	UpdateEnemy();
	//通常敵とマップの当たり判定
	CheckMapNomalEnemyCollision();
	//ソード敵とマップの当たり判定
	CheckMapSwordEnemyCollision();
	//ミラー敵とマップの当たり判定
	CheckMapMirrorEnemyCollision();

	//剣を更新
	UpdateSword();

	// その他当たり判定
	CheckCollision();
}

void DrawPlayScene()
{
	//背景描画
	DrawBackGround();

	// マップ描画
	DrawMap();

	// プレイヤー描画
	DrawPlayer();

	//弾を描画
	DrawBullet();

	//敵を描画
	DrawEnemy();

	//剣を描画
	DrawSword();

	// カメラ描画
	DrawCamera();
}

void FinPlayScene()
{
	//背景終了
	FinBackGround();

	// マップ終了
	FinMap();

	// プレイヤー終了
	FinPlayer();

	//弾を終了
	FinBullet();

	//敵を終了
	FinEnemy();

	//剣を終了
	FinSword();

	// BGM停止
	StopBGM(BGM_PLAY);
}
