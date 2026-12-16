#include "MirrorEnemy.h"
#include "../Enemy/Enemy.Parameter.h"
#include "../Input/Input.h"
#include "../Player/Player.h"
#include <math.h>
#include "../Weapon/Sword.h"

//ノーマル敵関連
#define MIRROR_ENEMY_MOVE_SPEED (5.5f)
#define MIRROR_ENEMY_DEFAULT_POS_X		(600.0f)
#define MIRROR_ENEMY_DEFAULT_POS_Y		(700.0f)
#define MIRROR_ENEMY_MAP_COLLISION_OFFSET (0.10f)
#define MIRROR_ENEMY_FROZEN_TIME (600)

// ジャンプ力
#define MIRROR_ENEMY_JUMP_POWER (10.0f)

// 重力
#define MIRROR_ENEMY_GRAVITY (0.45f)

void CalcBoxCollision(EnemyData mirrorenemy, float& x, float& y, float& w, float& h);

EnemyData g_MirrorEnemyData = { 0 };
EnemyData g_PrevMirrorEnemyData = { 0 };

MirrorEnemyMotion g_MirrorEnemyMotion = { 0 };

void InitMirrorEnemy()
{
	g_MirrorEnemyData.active = false;

	g_MirrorEnemyData.pos.x = 0;
	g_MirrorEnemyData.pos.y = 0;
	g_MirrorEnemyData.move.x = 0;
	g_MirrorEnemyData.move.y = 0;
	g_MirrorEnemyData.frozenTime = 0;
}

void CreateMirrorEnemy(VECTOR pos)
{
	g_MirrorEnemyData.active = true;

	g_MirrorEnemyData.pos.x = pos.x;
	g_MirrorEnemyData.pos.y = pos.y;
	// 矩形判定設定
	g_MirrorEnemyData.boxCollision.width = MIRROR_ENEMY_BOX_COLLISION_WIDTH;
	g_MirrorEnemyData.boxCollision.height = MIRROR_ENEMY_BOX_COLLISION_HEIGHT;
}

void LoadMirrorEnemy()
{
	//画像
	g_MirrorEnemyMotion.walkR = LoadGraph("Data/Enemy/Enemy_Mirror_R.png");
	g_MirrorEnemyMotion.walkL = LoadGraph("Data/Enemy/Enemy_Mirror_L.png");
	g_MirrorEnemyMotion.frozenR = LoadGraph("Data/Enemy/EnemyFrozenR.png");
	g_MirrorEnemyMotion.frozenL = LoadGraph("Data/Enemy/EnemyFrozenL.png");
}

void StepMirrorEnemy()
{
	if (!g_MirrorEnemyData.active) return;

	g_MirrorEnemyData.move.x = 0.0f;

	//重力
	if (!g_MirrorEnemyData.frozen)
	{
		g_MirrorEnemyData.move.y += MIRROR_ENEMY_GRAVITY;
	}
	else
	{
		g_MirrorEnemyData.move.y = 0.0f;
	}

	if (g_MirrorEnemyData.move.y > 20.0f)
	{
		g_MirrorEnemyData.move.y = 0.0f;
	}

	g_PrevMirrorEnemyData = g_MirrorEnemyData;

}

void UpdateMirrorEnemy()
{
	if (!g_MirrorEnemyData.active) return;

	PlayerData* player = GetPlayer();
	PlayerData* prevplayer = GetPrevPlayer();

	float diffx = player->pos.x - prevplayer->pos.x;

	float diffy = player->pos.y - prevplayer->pos.y;

	//プレイヤーと同じ動きをさせる処理 + 凍っていたら動きを0に
	if (IsInputKey(KEY_LEFT))
	{
		if (!g_MirrorEnemyData.frozen)
		{
			g_MirrorEnemyData.move.x = diffx;
		}
		else
		{
			g_MirrorEnemyData.move.x = 0;
		}
	}
	if (IsInputKey(KEY_RIGHT))
	{
		if (!g_MirrorEnemyData.frozen)
		{
			g_MirrorEnemyData.move.x = diffx;
		}
		else
		{
			g_MirrorEnemyData.move.x = 0;
		}
	}

	if (IsTriggerKey(KEY_SPACE) && !g_MirrorEnemyData.isAir)
	{
		if (!g_MirrorEnemyData.frozen)
		{
			g_MirrorEnemyData.move.y = diffy;
		}
		else
		{
			g_MirrorEnemyData.move.y = 0;
		}
	}

	//float dir = player->pos.x - g_MirrorEnemyData.pos.x;

	//float min = fabs(dir) < MIRROR_ENEMY_MOVE_SPEED / 5 ?
	//	fabs(dir) :
	//	MIRROR_ENEMY_MOVE_SPEED / 5;

	////自動追尾
	//if (dir > 0)
	//{
	//	if (!g_MirrorEnemyData.frozen)
	//	{
	//		g_MirrorEnemyData.move.x += min;
	//	}
	//	else
	//	{
	//		g_MirrorEnemyData.move.x += 0;
	//	}
	//}
	//else if (dir < 0)
	//{
	//	if (!g_MirrorEnemyData.frozen)
	//	{
	//		g_MirrorEnemyData.move.x -= min;
	//	}
	//	else
	//	{
	//		g_MirrorEnemyData.move.x -= 0;
	//	}

	//}

	// 上昇しているもしくは落ちている場合は空中フラグを立てる
	if (g_MirrorEnemyData.move.y < 0.0f || g_MirrorEnemyData.move.y > MIRROR_ENEMY_GRAVITY)
	{
		g_MirrorEnemyData.isAir = true;
	}

	if (g_MirrorEnemyData.frozenTime <= 0)
	{
		g_MirrorEnemyData.frozen = false;
	}

	//プレイヤーより右にいると左を向く
	if (player->pos.x < g_MirrorEnemyData.pos.x)
	{
		if (g_MirrorEnemyData.frozen == true) //凍っている
		{

		}
		else //凍っていない
		{
			g_MirrorEnemyData.isTurn = true;
		}
	}
	//プレイヤーより左にいると右を向く
	if (player->pos.x >= g_MirrorEnemyData.pos.x)
	{
		if (g_MirrorEnemyData.frozen == true) //凍っている
		{

		}
		else //凍っていない
		{
			g_MirrorEnemyData.isTurn = false;
		}
	}

	//凍っている時間の処理
	if (g_MirrorEnemyData.frozen == true)
	{
		g_MirrorEnemyData.frozenTime--;
	}

	//移動処理
	g_MirrorEnemyData.pos.x += g_MirrorEnemyData.move.x;
	g_MirrorEnemyData.pos.y += g_MirrorEnemyData.move.y;
}

void DrawMirrorEnemy()
{
	if (!g_MirrorEnemyData.active) return;

	PlayerData* player = GetPlayer();

	float imageWidth = 60;
	float imageHeight = 65;
	float drawEnemyX = g_MirrorEnemyData.pos.x + (g_MirrorEnemyData.boxCollision.width / 2.0f) - (imageWidth / 2.0f);
	float drawEnemyY = g_MirrorEnemyData.pos.y + g_MirrorEnemyData.boxCollision.height - imageHeight;

	//プレイヤーより右にいると左を向く
	if (g_MirrorEnemyData.isTurn)
	{
		if (g_MirrorEnemyData.frozen) //凍っている
		{
			DrawGraph(drawEnemyX, drawEnemyY, g_MirrorEnemyMotion.frozenL, TRUE);
		}
		else //凍っていない
		{
			DrawGraph(drawEnemyX, drawEnemyY, g_MirrorEnemyMotion.walkL, TRUE);
		}
	}
	//プレイヤーより左にいると右を向く
	if (!g_MirrorEnemyData.isTurn)
	{
		if (g_MirrorEnemyData.frozen) //凍っている
		{
			DrawGraph(drawEnemyX, drawEnemyY, g_MirrorEnemyMotion.frozenR, TRUE);
		}
		else //凍っていない
		{
			DrawGraph(drawEnemyX, drawEnemyY, g_MirrorEnemyMotion.walkR, TRUE);
		}
	}
}

void FinMirrorEnemy()
{

}

EnemyData* GetMirrorEnemy()
{
	return &g_MirrorEnemyData;
}

void MirrorEnemyHitNormalBlockX(MapChipData mapChipData)
{
	EnemyData mirrorenemy = g_MirrorEnemyData;
	BlockData* block = mapChipData.data;
	const float POS_OFFSET = MIRROR_ENEMY_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = MIRROR_ENEMY_MAP_COLLISION_OFFSET * 2;

	// ターンフラグは前回のものにしないと反転した分ずれる
	mirrorenemy.isTurn = g_PrevMirrorEnemyData.isTurn;

	// Y移動を戻し、横に当たっているかチェック
	mirrorenemy.pos.x = g_MirrorEnemyData.pos.x;
	mirrorenemy.pos.y = g_PrevMirrorEnemyData.pos.y;

	// 当たり判定のボックス計算
	float x, y, w, h;
	CalcBoxCollision(mirrorenemy, x, y, w, h);

	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET,
		block->pos.x, block->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		// 左からあたったか
		if (mirrorenemy.move.x > 0.0f)
		{
			// 左に押し出す
			g_MirrorEnemyData.pos.x -= (x + w) - block->pos.x;
		}
		// 右からあたったか
		else if (mirrorenemy.move.x < 0.0f)
		{
			// 右に押し出す
			g_MirrorEnemyData.pos.x += (block->pos.x + MAP_CHIP_WIDTH) - x;
		}
	}
}

void MirrorEnemyHitNormalBlockY(MapChipData mapChipData)
{
	EnemyData mirrorenemy = g_MirrorEnemyData;
	BlockData* block = mapChipData.data;
	const float POS_OFFSET = MIRROR_ENEMY_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = MIRROR_ENEMY_MAP_COLLISION_OFFSET * 2;

	// ターンフラグは前回のものにしないと反転した分ずれる
	mirrorenemy.isTurn = g_PrevMirrorEnemyData.isTurn;

	// 当たり判定のボックス計算
	float x, y, w, h;
	CalcBoxCollision(mirrorenemy, x, y, w, h);

	// まだ当たっているなら縦に当たっている
	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET,
		block->pos.x, block->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		// Y移動量を0にする
		g_MirrorEnemyData.move.y = 0.0f;

		// 上からあたったか
		if (mirrorenemy.move.y > 0.0f)
		{
			// 上に押し出す
			g_MirrorEnemyData.pos.y -= (y + h) - block->pos.y;
			g_MirrorEnemyData.isAir = false;
		}
		// 下からあたったか
		else if (mirrorenemy.move.y < 0.0f)
		{
			// 下に押し出す
			g_MirrorEnemyData.pos.y += (block->pos.y + MAP_CHIP_WIDTH) - y;
		}
	}
}

void MirrorEnemyHitNetX(MapChipData mapChipData)
{
	EnemyData mirrorenemy = g_MirrorEnemyData;
	NetData* net = mapChipData.Ndata;

	const float POS_OFFSET = MIRROR_ENEMY_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = MIRROR_ENEMY_MAP_COLLISION_OFFSET * 2;

	// ターンフラグは前回のものにしないと反転した分ずれる
	mirrorenemy.isTurn = g_PrevMirrorEnemyData.isTurn;

	// Y移動を戻し、横に当たっているかチェック
	mirrorenemy.pos.x = g_MirrorEnemyData.pos.x;
	mirrorenemy.pos.y = g_PrevMirrorEnemyData.pos.y;

	// 当たり判定のボックス計算
	float x, y, w, h;
	CalcBoxCollision(mirrorenemy, x, y, w, h);

	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET,
		net->pos.x, net->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		// 左からあたったか
		if (mirrorenemy.move.x > 0.0f)
		{
			// 左に押し出す
			g_MirrorEnemyData.pos.x -= (x + w) - net->pos.x;
		}
		// 右からあたったか
		else if (mirrorenemy.move.x < 0.0f)
		{
			// 右に押し出す
			g_MirrorEnemyData.pos.x += (net->pos.x + MAP_CHIP_WIDTH) - x;
		}
	}
}

void MirrorEnemyHitNetY(MapChipData mapChipData)
{
	EnemyData mirrorenemy = g_MirrorEnemyData;
	NetData* net = mapChipData.Ndata;

	const float POS_OFFSET = MIRROR_ENEMY_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = MIRROR_ENEMY_MAP_COLLISION_OFFSET * 2;

	// ターンフラグは前回のものにしないと反転した分ずれる
	mirrorenemy.isTurn = g_PrevMirrorEnemyData.isTurn;

	// 当たり判定のボックス計算
	float x, y, w, h;
	CalcBoxCollision(mirrorenemy, x, y, w, h);

	// まだ当たっているなら縦に当たっている
	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET,
		net->pos.x, net->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		// Y移動量を0にする
		g_MirrorEnemyData.move.y = 0.0f;

		// 上からあたったか
		if (mirrorenemy.move.y > 0.0f)
		{
			// 上に押し出す
			g_MirrorEnemyData.pos.y -= (y + h) - net->pos.y;
			g_MirrorEnemyData.isAir = false;
		}
		// 下からあたったか
		else if (mirrorenemy.move.y < 0.0f)
		{
			// 下に押し出す
			g_MirrorEnemyData.pos.y += (net->pos.y + MAP_CHIP_WIDTH) - y;
		}
	}
}

void CalcBoxCollisionMirror(EnemyData mirrorenemy, float& x, float& y, float& w, float& h)
{
	//矩形
	x = mirrorenemy.pos.x;
	y = mirrorenemy.pos.y;
	w = mirrorenemy.boxCollision.width;
	h = mirrorenemy.boxCollision.height;
}

void MirrorEnemyHitPlayer()
{
	g_MirrorEnemyData.active = false;
}

void BulletHitMirrorEnemy()
{
	if (g_MirrorEnemyData.frozenTime >= 0)
	{
		g_MirrorEnemyData.frozen = true;
	}
	g_MirrorEnemyData.frozenTime = MIRROR_ENEMY_FROZEN_TIME;
}
