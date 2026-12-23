#include "NomalEnemy.h"
#include "../Enemy/Enemy.Parameter.h"
#include "../Input/Input.h"
#include "../Player/Player.h"
#include <math.h>
#include "../Weapon/Sword.h"

//ノーマル敵関連
#define NOMAL_ENEMY_MOVE_SPEED (5.5f)
#define NOMAL_ENEMY_DEFAULT_POS_X		(600.0f)
#define NOMAL_ENEMY_DEFAULT_POS_Y		(700.0f)
#define NOMAL_ENEMY_MAP_COLLISION_OFFSET (0.10f)
#define NOMAL_ENEMY_FROZEN_TIME (600)

// ジャンプ力
#define NOMAL_ENEMY_JUMP_POWER (10.0f)

// 重力
#define NOMAL_ENEMY_GRAVITY (0.45f)

void CalcBoxCollision(EnemyData nomalenemy, float& x, float& y, float& w, float& h);

EnemyData g_NomalEnemyData = { 0 };
EnemyData g_PrevNomalEnemyData = { 0 };

EnemyMotion g_EnemyMotion = { 0 };

void InitNomalEnemy()
{
	g_NomalEnemyData.active = false;

	g_NomalEnemyData.pos.x = 0;
	g_NomalEnemyData.pos.y = 0;
	g_NomalEnemyData.move.x = 0;
	g_NomalEnemyData.move.y = 0;
	g_NomalEnemyData.frozenTime = 0;
}

void CreateNomalEnemy(VECTOR pos)
{
	g_NomalEnemyData.active = true;

	g_NomalEnemyData.pos.x = pos.x;
	g_NomalEnemyData.pos.y = pos.y;
	// 矩形判定設定
	g_NomalEnemyData.boxCollision.width = NOMAL_ENEMY_BOX_COLLISION_WIDTH;
	g_NomalEnemyData.boxCollision.height = NOMAL_ENEMY_BOX_COLLISION_HEIGHT;
}

void LoadNomalEnemy()
{
	//画像
	g_EnemyMotion.walkR = LoadGraph("Data/Enemy/Enemy_Black_R.png");
	g_EnemyMotion.walkL = LoadGraph("Data/Enemy/Enemy_Black_L.png");
	g_EnemyMotion.frozenR = LoadGraph("Data/Enemy/EnemyFrozenR.png");
	g_EnemyMotion.frozenL = LoadGraph("Data/Enemy/EnemyFrozenL.png");
}

void StepNomalEnemy()
{
	if (!g_NomalEnemyData.active) return;

	g_NomalEnemyData.move.x = 0.0f;

	//重力
	if (!g_NomalEnemyData.frozen)
	{
		g_NomalEnemyData.move.y += NOMAL_ENEMY_GRAVITY;
	}
	else
	{
		g_NomalEnemyData.move.y = 0.0f;
	}

	if (g_NomalEnemyData.move.y > 20.0f)
	{
		g_NomalEnemyData.move.y = 0.0f;
	}

	g_PrevNomalEnemyData = g_NomalEnemyData;

}

void UpdateNomalEnemy()
{
	if (!g_NomalEnemyData.active) return;

	PlayerData* player = GetPlayer();
	PlayerData* prevplayer = GetPrevPlayer();

	float diffx = player->pos.x - prevplayer->pos.x;

	float diffy = player->pos.y - prevplayer->pos.y;

	//プレイヤーと同じ動きをさせる処理 + 凍っていたら動きを0に
	//if (IsInputKey(KEY_LEFT))
	//{
	//	if (!g_NomalEnemyData.frozen)
	//	{
	//		g_NomalEnemyData.move.x = diffx;
	//	}
	//	else
	//	{
	//		g_NomalEnemyData.move.x = 0;
	//	}
	//}
	//if (IsInputKey(KEY_RIGHT))
	//{
	//	if (!g_NomalEnemyData.frozen)
	//	{
	//		g_NomalEnemyData.move.x = diffx;
	//	}
	//	else
	//	{
	//		g_NomalEnemyData.move.x = 0;
	//	}
	//}

	if (IsTriggerKey(KEY_SPACE) && !g_NomalEnemyData.isAir)
	{
		if (!g_NomalEnemyData.frozen)
		{
			g_NomalEnemyData.move.y = diffy;
		}
		else
		{
			g_NomalEnemyData.move.y = 0;
		}
	}

	//計算
	float dir = player->pos.x - g_NomalEnemyData.pos.x;

	float min = fabs(dir) < NOMAL_ENEMY_MOVE_SPEED / 2 ?
		fabs(dir) :
		NOMAL_ENEMY_MOVE_SPEED / 2;

	//自動追尾
	if (dir > 0)
	{
		if (!g_NomalEnemyData.frozen)
		{
			g_NomalEnemyData.move.x += min;
		}
		else
		{
			g_NomalEnemyData.move.x += 0;
		}
	}
	else if (dir < 0)
	{
		if (!g_NomalEnemyData.frozen)
		{
			g_NomalEnemyData.move.x -= min;
		}
		else
		{
			g_NomalEnemyData.move.x -= 0;
		}
	}

	// 上昇しているもしくは落ちている場合は空中フラグを立てる
	if (g_NomalEnemyData.move.y < 0.0f || g_NomalEnemyData.move.y > NOMAL_ENEMY_GRAVITY)
	{
		g_NomalEnemyData.isAir = true;
	}

	if (g_NomalEnemyData.frozenTime <= 0)
	{
		g_NomalEnemyData.frozen = false;
	}

	//プレイヤーより右にいると左を向く
	if (player->pos.x < g_NomalEnemyData.pos.x)
	{
		if (g_NomalEnemyData.frozen == true) //凍っている
		{

		}
		else //凍っていない
		{
			g_NomalEnemyData.isTurn = true;
		}
	}
	//プレイヤーより左にいると右を向く
	if (player->pos.x >= g_NomalEnemyData.pos.x)
	{
		if (g_NomalEnemyData.frozen == true) //凍っている
		{

		}
		else //凍っていない
		{
			g_NomalEnemyData.isTurn = false;
		}
	}

	//凍っている時間の処理
	if (g_NomalEnemyData.frozen == true)
	{
		g_NomalEnemyData.frozenTime--;
	}

	//移動処理
	g_NomalEnemyData.pos.x += g_NomalEnemyData.move.x;
	g_NomalEnemyData.pos.y += g_NomalEnemyData.move.y;
}

void DrawNomalEnemy()
{
	if (!g_NomalEnemyData.active) return;

	PlayerData* player = GetPlayer();

	float imageWidth = 60;
	float imageHeight = 65;
	float drawEnemyX = g_NomalEnemyData.pos.x + (g_NomalEnemyData.boxCollision.width / 2.0f) - (imageWidth / 2.0f);
	float drawEnemyY = g_NomalEnemyData.pos.y + g_NomalEnemyData.boxCollision.height - imageHeight;

	//プレイヤーより右にいると左を向く
	if (g_NomalEnemyData.isTurn)
	{
		if (g_NomalEnemyData.frozen) //凍っている
		{
			DrawGraph(drawEnemyX, drawEnemyY, g_EnemyMotion.frozenL, TRUE);
		}
		else //凍っていない
		{
			DrawGraph(drawEnemyX, drawEnemyY, g_EnemyMotion.walkL, TRUE);
		}
	}
	//プレイヤーより左にいると右を向く
	if (!g_NomalEnemyData.isTurn)
	{
		if (g_NomalEnemyData.frozen) //凍っている
		{
			DrawGraph(drawEnemyX, drawEnemyY, g_EnemyMotion.frozenR, TRUE);
		}
		else //凍っていない
		{
			DrawGraph(drawEnemyX, drawEnemyY, g_EnemyMotion.walkR, TRUE);
		}
	}
}

void FinNomalEnemy()
{

}

EnemyData* GetNomalEnemy()
{
	return &g_NomalEnemyData;
}

void NomalEnemyHitNormalBlockX(MapChipData mapChipData)
{
	EnemyData nomalenemy = g_NomalEnemyData;
	BlockData* block = mapChipData.data;
	const float POS_OFFSET = NOMAL_ENEMY_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = NOMAL_ENEMY_MAP_COLLISION_OFFSET * 2;

	// ターンフラグは前回のものにしないと反転した分ずれる
	nomalenemy.isTurn = g_PrevNomalEnemyData.isTurn;

	// Y移動を戻し、横に当たっているかチェック
	nomalenemy.pos.x = g_NomalEnemyData.pos.x;
	nomalenemy.pos.y = g_PrevNomalEnemyData.pos.y;

	// 当たり判定のボックス計算
	float x, y, w, h;
	CalcBoxCollision(nomalenemy, x, y, w, h);

	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET,
		block->pos.x, block->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		// 左からあたったか
		if (nomalenemy.move.x > 0.0f)
		{
			// 左に押し出す
			g_NomalEnemyData.pos.x -= (x + w) - block->pos.x;
		}
		// 右からあたったか
		else if (nomalenemy.move.x < 0.0f)
		{
			// 右に押し出す
			g_NomalEnemyData.pos.x += (block->pos.x + MAP_CHIP_WIDTH) - x;
		}
	}
}

void NomalEnemyHitNormalBlockY(MapChipData mapChipData)
{
	EnemyData nomalenemy = g_NomalEnemyData;
	BlockData* block = mapChipData.data;
	const float POS_OFFSET = NOMAL_ENEMY_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = NOMAL_ENEMY_MAP_COLLISION_OFFSET * 2;

	// ターンフラグは前回のものにしないと反転した分ずれる
	nomalenemy.isTurn = g_PrevNomalEnemyData.isTurn;

	// 当たり判定のボックス計算
	float x, y, w, h;
	CalcBoxCollision(nomalenemy, x, y, w, h);

	// まだ当たっているなら縦に当たっている
	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET,
		block->pos.x, block->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		// Y移動量を0にする
		g_NomalEnemyData.move.y = 0.0f;

		// 上からあたったか
		if (nomalenemy.move.y > 0.0f)
		{
			// 上に押し出す
			g_NomalEnemyData.pos.y -= (y + h) - block->pos.y;
			g_NomalEnemyData.isAir = false;
		}
		// 下からあたったか
		else if (nomalenemy.move.y < 0.0f)
		{
			// 下に押し出す
			g_NomalEnemyData.pos.y += (block->pos.y + MAP_CHIP_WIDTH) - y;
		}
	}
}

void NomalEnemyHitNetX(MapChipData mapChipData)
{
	EnemyData nomalenemy = g_NomalEnemyData;
	NetData* net = mapChipData.Ndata;

	const float POS_OFFSET = NOMAL_ENEMY_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = NOMAL_ENEMY_MAP_COLLISION_OFFSET * 2;

	// ターンフラグは前回のものにしないと反転した分ずれる
	nomalenemy.isTurn = g_PrevNomalEnemyData.isTurn;

	// Y移動を戻し、横に当たっているかチェック
	nomalenemy.pos.x = g_NomalEnemyData.pos.x;
	nomalenemy.pos.y = g_PrevNomalEnemyData.pos.y;

	// 当たり判定のボックス計算
	float x, y, w, h;
	CalcBoxCollision(nomalenemy, x, y, w, h);

	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET,
		net->pos.x, net->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		// 左からあたったか
		if (nomalenemy.move.x > 0.0f)
		{
			// 左に押し出す
			g_NomalEnemyData.pos.x -= (x + w) - net->pos.x;
		}
		// 右からあたったか
		else if (nomalenemy.move.x < 0.0f)
		{
			// 右に押し出す
			g_NomalEnemyData.pos.x += (net->pos.x + MAP_CHIP_WIDTH) - x;
		}
	}
}

void NomalEnemyHitNetY(MapChipData mapChipData)
{
	EnemyData nomalenemy = g_NomalEnemyData;
	NetData* net = mapChipData.Ndata;

	const float POS_OFFSET = NOMAL_ENEMY_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = NOMAL_ENEMY_MAP_COLLISION_OFFSET * 2;

	// ターンフラグは前回のものにしないと反転した分ずれる
	nomalenemy.isTurn = g_PrevNomalEnemyData.isTurn;

	// 当たり判定のボックス計算
	float x, y, w, h;
	CalcBoxCollision(nomalenemy, x, y, w, h);

	// まだ当たっているなら縦に当たっている
	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET,
		net->pos.x, net->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		// Y移動量を0にする
		g_NomalEnemyData.move.y = 0.0f;

		// 上からあたったか
		if (nomalenemy.move.y > 0.0f)
		{
			// 上に押し出す
			g_NomalEnemyData.pos.y -= (y + h) - net->pos.y;
			g_NomalEnemyData.isAir = false;
		}
		// 下からあたったか
		else if (nomalenemy.move.y < 0.0f)
		{
			// 下に押し出す
			g_NomalEnemyData.pos.y += (net->pos.y + MAP_CHIP_WIDTH) - y;
		}
	}
}

void CalcBoxCollision(EnemyData nomalenemy, float& x, float& y, float& w, float& h)
{
	//矩形
	x = nomalenemy.pos.x;
	y = nomalenemy.pos.y;
	w = nomalenemy.boxCollision.width;
	h = nomalenemy.boxCollision.height;
}

void NomalEnemyHitPlayer()
{
	g_NomalEnemyData.active = false;
}

void FrozenBulletHitNomalEnemy()
{
	if (g_NomalEnemyData.frozenTime >= 0)
	{
		g_NomalEnemyData.frozen = true;
	}
	g_NomalEnemyData.frozenTime = NOMAL_ENEMY_FROZEN_TIME;
}

void MeltBulletFrozenNomalEnemy()
{
	g_NomalEnemyData.frozen = false;

	g_NomalEnemyData.frozenTime = NOMAL_ENEMY_FROZEN_TIME;
}
