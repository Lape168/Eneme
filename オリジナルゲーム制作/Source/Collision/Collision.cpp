#include "DxLib.h"
#include "Collision.h"
#include "../Player/Player.h"
#include "../Enemy/EnemyManager.h"
#include "../Enemy/Nomal.h"
#include "../Enemy/SwordEnemy.h"
#include "../Bullet/BulletManager.h"
#include "../Bullet/StraightBullet.h"
#include "../Weapon/Sword.h"
#include "../Map/Block.h"
#include "../Map/Key.h"
#include "../Map/Net.h"
#include "../Map/Goal.h"
#include "../Map//MapManager.h"
#include <math.h>
#include <cmath>


SwordData* sword = GetSword();

//bool CheckRotRectAndRect(
//	float rotX,      // 回転矩形中心X
//	float rotY,      // 回転矩形中心Y
//	float rotW,
//	float rotH,
//	float angle,     // ラジアン
//
//	float rectX,     // 非回転矩形左上X
//	float rectY,
//	float rectW,
//	float rectH)
//{
//	// 回転矩形のローカル空間へ変換する行列
//	float cosA = cosf(-angle);
//	float sinA = sinf(-angle);
//
//	// AABBの4頂点
//	float px[4] =
//	{
//		rectX,
//		rectX + rectW,
//		rectX + rectW,
//		rectX
//	};
//
//	float py[4] =
//	{
//		rectY,
//		rectY,
//		rectY + rectH,
//		rectY + rectH
//	};
//
//	// 変換後のAABBを作る
//	float minX = 999999.0f;
//	float maxX = -999999.0f;
//	float minY = 999999.0f;
//	float maxY = -999999.0f;
//
//	for (int i = 0; i < 4; i++)
//	{
//		float dx = px[i] - rotX;
//		float dy = py[i] - rotY;
//
//		float lx = dx * cosA - dy * sinA;
//		float ly = dx * sinA + dy * cosA;
//
//		if (lx < minX) minX = lx;
//		if (lx > maxX) maxX = lx;
//		if (ly < minY) minY = ly;
//		if (ly > maxY) maxY = ly;
//	}
//
//	// 回転矩形はローカル空間では普通の矩形
//	float leftA = -rotW * 0.5f;
//	float rightA = rotW * 0.5f;
//	float topA = -rotH * 0.5f;
//	float bottomA = rotH * 0.5f;
//
//	return
//		leftA < maxX &&
//		rightA > minX &&
//		topA < maxY &&
//		bottomA > minY;
struct Vec2
{
	float x;
	float y;
};

static float Dot(const Vec2& a, const Vec2& b)
{
	return a.x * b.x + a.y * b.y;
}

static void ProjectPolygon(
	const Vec2* points,
	int count,
	const Vec2& axis,
	float& min,
	float& max)
{
	min = max = Dot(points[0], axis);

	for (int i = 1; i < count; i++)
	{
		float p = Dot(points[i], axis);

		if (p < min) min = p;
		if (p > max) max = p;
	}
}

static bool OverlapOnAxis(
	const Vec2* polyA,
	const Vec2* polyB,
	const Vec2& axis)
{
	float minA, maxA;
	float minB, maxB;

	ProjectPolygon(polyA, 4, axis, minA, maxA);
	ProjectPolygon(polyB, 4, axis, minB, maxB);

	return !(maxA < minB || maxB < minA);
}

bool CheckRotRectAndRect(
	float rotX,
	float rotY,
	float rotW,
	float rotH,
	float angle,
	float rectX,
	float rectY,
	float rectW,
	float rectH)
{
	Vec2 obb[4];

	float hw = rotW * 0.5f;
	float hh = rotH * 0.5f;

	float c = cosf(angle);
	float s = sinf(angle);

	// 回転矩形
	obb[0] = { rotX + (-hw * c - -hh * s),
			   rotY + (-hw * s + -hh * c) };

	obb[1] = { rotX + (hw * c - -hh * s),
			   rotY + (hw * s + -hh * c) };

	obb[2] = { rotX + (hw * c - hh * s),
			   rotY + (hw * s + hh * c) };

	obb[3] = { rotX + (-hw * c - hh * s),
			   rotY + (-hw * s + hh * c) };

	// AABB
	Vec2 aabb[4] =
	{
		{rectX, rectY},
		{rectX + rectW, rectY},
		{rectX + rectW, rectY + rectH},
		{rectX, rectY + rectH}
	};

	// 分離軸
	Vec2 axes[4];

	axes[0] =
	{
		obb[1].x - obb[0].x,
		obb[1].y - obb[0].y
	};

	axes[1] =
	{
		obb[3].x - obb[0].x,
		obb[3].y - obb[0].y
	};

	axes[2] = { 1.0f, 0.0f };
	axes[3] = { 0.0f, 1.0f };

	// 正規化
	for (int i = 0; i < 4; i++)
	{
		float len =
			sqrtf(
				axes[i].x * axes[i].x +
				axes[i].y * axes[i].y);

		axes[i].x /= len;
		axes[i].y /= len;
	}

	// SAT
	for (int i = 0; i < 4; i++)
	{
		if (!OverlapOnAxis(obb, aabb, axes[i]))
		{
			return false;
		}
	}

	return true;
}

// 矩形と点の当たり判定
// 引数
// squarePosX:矩形の左上X座標
// squarePosY:矩形の左上Y座標
// squareWidth:矩形の横幅
// squareHeight:矩形の高さ
// pointX:点のX座標
// pointY:点のY座標
// 戻り値
// 当たっていればtrue
bool CheckSquarePoint(float squarePosX, float squarePosY, float squareWidth, float squareHeight, float pointX, float pointY)
{
	// 点のX座標が矩形の間にあるか
	if (pointX >= squarePosX && pointX <= (squarePosX + squareWidth))
	{
		// 点のY座標が矩形の間にあるか
		if (pointY >= squarePosY && (pointY <= squarePosY + squareHeight))
		{
			// 当たっている
			return true;
		}
	}

	return false;
}

// 矩形と矩形の当たり判定
// 引数
// squareA_PosX:矩形Aの左上X座標
// squareA_PosY:矩形Aの左上Y座標
// squareA_Width:矩形Aの横幅
// squareA_Height:矩形Aの高さ
// squareB_PosX:矩形Bの左上X座標
// squareB_PosY:矩形Bの左上Y座標
// squareB_Width:矩形Bの横幅
// squareB_Height:矩形Bの高さ
// 戻り値
// 当たっていればtrue
bool CheckSquareSquare(float squareA_PosX, float squareA_PosY, float squareA_Width, float squareA_Height, float squareB_PosX, float squareB_PosY, float squareB_Width, float squareB_Height)
{
	// 矩形Aの各辺の位置を計算する
	float leftA = squareA_PosX;
	float rightA = squareA_PosX + squareA_Width;
	float topA = squareA_PosY;
	float bottomA = squareA_PosY + squareA_Height;

	// 矩形Bの各辺の位置を計算する
	float leftB = squareB_PosX;
	float rightB = squareB_PosX + squareB_Width;
	float topB = squareB_PosY;
	float bottomB = squareB_PosY + squareB_Height;

	// 左右の辺がめり込んでいるかチェック
	if (rightA > leftB && leftA < rightB)
	{
		// 上下の片がめり込んでいるかチェック
		if (bottomA > topB && topA < bottomB)
		{
			// 当たっている
			return true;
		}
	}

	return false;
}

// 円と点の当たり判定
// 引数
// circlePosX:円の中心座標（X）
// circlePosY:円の中心座用（Y）
// circleRadius:円の半径
// pointX:点のX座標
// pointY:点のY座標
// 戻り値
// 当たっていればtrue
bool CheckCirclePoint(float circlePosX, float circlePosY, float circleRadius, float pointX, float pointY)
{
	// 円の中心から点までの距離を計算する
	float distance = sqrtf((pointX - circlePosX) * (pointX - circlePosX) + (pointY - circlePosY) * (pointY - circlePosY));

	// 求めた距離が半径の長さ以下であれば当たっている
	if (distance <= circleRadius)
	{
		return true;
	}

	return false;
}

// 円と円の当たり判定
// 引数
// circleA_PosX:円Aの中心座標（X）
// circleA_PosY:円Aの中心座用（Y）
// circleA_Radius:円Aの半径
// circleB_PosX:円Bの中心座標（X）
// circleB_PosX:円Bの中心座用（Y）
// circleB_Radius:円Bの半径
// 戻り値
// 当たっていればtrue
bool CheckCircleCircle(float circleA_PosX, float circleA_PosY, float circleA_Radius, float circleB_PosX, float circleB_PosY, float circleB_Radius)
{
	// 円の中心間の距離を計算する
	float distance = sqrtf((circleB_PosX - circleA_PosX) * (circleB_PosX - circleA_PosX) + (circleB_PosY - circleA_PosY) * (circleB_PosY - circleA_PosY));

	// 中心間の距離が2つの円の半径の合計以下であれば当たっている
	if (distance <= (circleA_Radius + circleB_Radius))
	{
		return true;
	}

	return false;
}

void CheckPlayerHitNomalEnemy()
{
	PlayerData* player = GetPlayer();
	NomalEnemyData* nomalenemy = GetNomalEnemy();

	float playerleft = player->pos.x;
	float playerright = player->pos.x + player->boxCollision.height;
	float playertop = player->pos.y;
	float playerbottom = player->pos.y + player->boxCollision.width;

	float nomalenemyleft = nomalenemy->pos.x;
	float nomalenemyright = nomalenemy->pos.x + nomalenemy->boxCollision.height;
	float nomalenemytop = nomalenemy->pos.y;
	float nomalenemybottom = nomalenemy->pos.y + nomalenemy->boxCollision.width;

	if (!nomalenemy->frozen) //敵と触れたときにプレイヤーが死亡する処理
	{
		if (player->active == true)
		{
			// 左右の辺がめり込んでいるかチェック
			if (playerright > nomalenemyleft && playerleft < nomalenemyright)
			{
				// 上下の片がめり込んでいるかチェック
				if (playerbottom > nomalenemytop && playertop < nomalenemybottom)
				{
					PlayerHitNomalEnemy();
				}
			}
		}
	}
	else //敵が凍った時に足場にする処理
	{
		if (CheckSquareSquare(player->pos.x, player->pos.y - player->move.y, PLAYER_BOX_COLLISION_WIDTH, PLAYER_BOX_COLLISION_HEIGHT,
			nomalenemy->pos.x, nomalenemy->pos.y, NOMAL_ENEMY_BOX_COLLISION_WIDTH, NOMAL_ENEMY_BOX_COLLISION_HEIGHT))
		{
			// 左からあたったか
			if (player->move.x > 0.0f)
			{
				// 左に押し出す
				player->pos.x -= (player->pos.x + PLAYER_BOX_COLLISION_WIDTH) - nomalenemy->pos.x;
			}
			// 右からあたったか
			else if (player->move.x < 0.0f)
			{
				// 右に押し出す
				player->pos.x += (nomalenemy->pos.x + NOMAL_ENEMY_BOX_COLLISION_WIDTH) - player->pos.x;
			}
		}

		if (CheckSquareSquare(player->pos.x, player->pos.y, PLAYER_BOX_COLLISION_WIDTH, PLAYER_BOX_COLLISION_HEIGHT,
			nomalenemy->pos.x, nomalenemy->pos.y, NOMAL_ENEMY_BOX_COLLISION_WIDTH, NOMAL_ENEMY_BOX_COLLISION_HEIGHT))
		{
			// 上からあたったか
			if (player->move.y > 0.0f)
			{
				// 上に押し出す
				player->pos.y -= (player->pos.y + PLAYER_BOX_COLLISION_HEIGHT) - nomalenemy->pos.y;
				player->isAir = false;
			}
			// 下からあたったか
			else if (player->move.y < 0.0f)
			{
				// 下に押し出す
				player->pos.y += (nomalenemy->pos.y + NOMAL_ENEMY_BOX_COLLISION_HEIGHT) - player->pos.y;
			}
		}
	}
}

void CheckPlayerHitSwordEnemy()
{
	PlayerData* player = GetPlayer();
	SwordEnemyData* swordenemy = GetSwordEnemy();

	float playerleft = player->pos.x;
	float playerright = player->pos.x + player->boxCollision.height;
	float playertop = player->pos.y;
	float playerbottom = player->pos.y + player->boxCollision.width;

	float swordenemyleft = swordenemy->pos.x;
	float swordenemyright = swordenemy->pos.x + swordenemy->boxCollision.height;
	float swordenemytop = swordenemy->pos.y;
	float swordenemybottom = swordenemy->pos.y + swordenemy->boxCollision.width;

	if (!swordenemy->frozen) //敵と触れたときにプレイヤーが死亡する処理
	{
		if (player->active == true)
		{
			// 左右の辺がめり込んでいるかチェック
			if (playerright > swordenemyleft && playerleft < swordenemyright)
			{
				// 上下の片がめり込んでいるかチェック
				if (playerbottom > swordenemytop && playertop < swordenemybottom)
				{
					PlayerHitSwordEnemy();
				}
			}
		}
	}
	else //敵が凍った時に足場にする処理
	{
		if (CheckSquareSquare(player->pos.x, player->pos.y - player->move.y, PLAYER_BOX_COLLISION_WIDTH, PLAYER_BOX_COLLISION_HEIGHT,
			swordenemy->pos.x, swordenemy->pos.y, SWORD_ENEMY_BOX_COLLISION_WIDTH, SWORD_ENEMY_BOX_COLLISION_HEIGHT))
		{
			// 左からあたったか
			if (player->move.x > 0.0f)
			{
				// 左に押し出す
				player->pos.x -= (player->pos.x + PLAYER_BOX_COLLISION_WIDTH) - swordenemy->pos.x;
			}
			// 右からあたったか
			else if (player->move.x < 0.0f)
			{
				// 右に押し出す
				player->pos.x += (swordenemy->pos.x + SWORD_ENEMY_BOX_COLLISION_WIDTH) - player->pos.x;
			}
		}

		if (CheckSquareSquare(player->pos.x, player->pos.y, PLAYER_BOX_COLLISION_WIDTH, PLAYER_BOX_COLLISION_HEIGHT,
			swordenemy->pos.x, swordenemy->pos.y, SWORD_ENEMY_BOX_COLLISION_WIDTH, SWORD_ENEMY_BOX_COLLISION_HEIGHT))
		{
			// 上からあたったか
			if (player->move.y > 0.0f)
			{
				// 上に押し出す
				player->pos.y -= (player->pos.y + PLAYER_BOX_COLLISION_HEIGHT) - swordenemy->pos.y;
				player->isAir = false;
			}
			// 下からあたったか
			else if (player->move.y < 0.0f)
			{
				// 下に押し出す
				player->pos.y += (swordenemy->pos.y + SWORD_ENEMY_BOX_COLLISION_HEIGHT) - player->pos.y;
			}
		}
	}
}

void CheckPlayerBulletHitNomalEnemy()
{
	StraightBulletData* bullet = GetStraightBullet();
	NomalEnemyData* nomalenemy = GetNomalEnemy();

	float bulletleft = bullet->pos.x;
	float bulletright = bullet->pos.x + bullet->BoxCollison.height;
	float bullettop = bullet->pos.y;
	float bulletbottom = bullet->pos.y + bullet->BoxCollison.width;

	float nomalenemyleft = nomalenemy->pos.x;
	float nomalenemyright = nomalenemy->pos.x + nomalenemy->boxCollision.height;
	float nomalenemytop = nomalenemy->pos.y;
	float nomalenemybottom = nomalenemy->pos.y + nomalenemy->boxCollision.width;

	if (bullet->active == true)
	{
		if (bulletright > nomalenemyleft && bulletleft < nomalenemyright)
		{
			if (bulletbottom > nomalenemytop && bullettop < nomalenemybottom)
			{
				BulletHitNomalEnemy();
			}
		}
	}
}

void CheckPlayerBulletHitSwordEnemy()
{
	StraightBulletData* bullet = GetStraightBullet();
	SwordEnemyData* swordenemy = GetSwordEnemy();

	float bulletleft = bullet->pos.x;
	float bulletright = bullet->pos.x + bullet->BoxCollison.height;
	float bullettop = bullet->pos.y;
	float bulletbottom = bullet->pos.y + bullet->BoxCollison.width;

	float swordenemyleft = swordenemy->pos.x;
	float swordenemyright = swordenemy->pos.x + swordenemy->boxCollision.height;
	float swordenemytop = swordenemy->pos.y;
	float swordenemybottom = swordenemy->pos.y + swordenemy->boxCollision.width;

	if (bullet->active == true)
	{
		if (bulletright > swordenemyleft && bulletleft < swordenemyright)
		{
			if (bulletbottom > swordenemytop && bullettop < swordenemybottom)
			{
				BulletHitSwordEnemy();
			}
		}
	}
}

void CheckNomalEnemyHitSwordEnemy()
{
	SwordEnemyData* swordenemy = GetSwordEnemy();
	NomalEnemyData* nomalenemy = GetNomalEnemy();

	//float nomalenemyleft = nomalenemy->pos.x;
	//float nomalenemyright = nomalenemy->pos.x + nomalenemy->boxCollision.height;
	//float nomalenemytop = nomalenemy->pos.y;
	//float nomalenemybottom = nomalenemy->pos.y + nomalenemy->boxCollision.width;

	//float swordenemyleft = swordenemy->pos.x;
	//float swordenemyright = swordenemy->pos.x + swordenemy->boxCollision.height;
	//float swordenemytop = swordenemy->pos.y;
	//float swordenemybottom = swordenemy->pos.y + swordenemy->boxCollision.width;


	if (CheckSquareSquare(nomalenemy->pos.x, nomalenemy->pos.y - nomalenemy->move.y, NOMAL_ENEMY_BOX_COLLISION_WIDTH, NOMAL_ENEMY_BOX_COLLISION_HEIGHT,
		swordenemy->pos.x, swordenemy->pos.y, SWORD_ENEMY_BOX_COLLISION_WIDTH, SWORD_ENEMY_BOX_COLLISION_HEIGHT))
	{
		// 左からあたったか
		if (nomalenemy->move.x > 0.0f)
		{
			// 左に押し出す
			nomalenemy->pos.x -= (nomalenemy->pos.x + NOMAL_ENEMY_BOX_COLLISION_WIDTH) - swordenemy->pos.x;
		}
		// 右からあたったか
		else if (nomalenemy->move.x < 0.0f)
		{
			// 右に押し出す
			nomalenemy->pos.x += (swordenemy->pos.x + SWORD_ENEMY_BOX_COLLISION_WIDTH) - nomalenemy->pos.x;
		}
	}

	if (CheckSquareSquare(nomalenemy->pos.x, nomalenemy->pos.y, NOMAL_ENEMY_BOX_COLLISION_WIDTH, NOMAL_ENEMY_BOX_COLLISION_HEIGHT,
		swordenemy->pos.x, swordenemy->pos.y, SWORD_ENEMY_BOX_COLLISION_WIDTH, SWORD_ENEMY_BOX_COLLISION_HEIGHT))
	{
		// 上からあたったか
		if (nomalenemy->move.y > 0.0f)
		{
			// 上に押し出す
			nomalenemy->pos.y -= (nomalenemy->pos.y + NOMAL_ENEMY_BOX_COLLISION_HEIGHT) - swordenemy->pos.y;
			nomalenemy->isAir = false;
		}
		// 下からあたったか
		else if (nomalenemy->move.y < 0.0f)
		{
			// 下に押し出す
			nomalenemy->pos.y += (swordenemy->pos.y + SWORD_ENEMY_BOX_COLLISION_HEIGHT) - nomalenemy->pos.y;
		}
	}

}

void CheckPlayerHitSword()
{
	PlayerData* player = GetPlayer();
	SwordData* sword = GetSword();
	SwordEnemyData* swordenemy = GetSwordEnemy();

	float playerleft = player->pos.x;
	float playerright = player->pos.x + player->boxCollision.height;
	float playertop = player->pos.y;
	float playerbottom = player->pos.y + player->boxCollision.width;

	float swordleft = sword->pos.x;
	float swordright = sword->pos.x + sword->boxCollision.height;
	float swordtop = sword->pos.y;
	float swordbottom = sword->pos.y + sword->boxCollision.width;

	if (CheckRotRectAndRect(
		sword->pos.x + SWORD_BOXCOLLISION_OFFEST_X + sword->boxCollision.width / 2 - 2,
		sword->pos.y + SWORD_BOXCOLLISION_OFFEST_Y + sword->boxCollision.height / 2 - 30,
		sword->boxCollision.width,
		sword->boxCollision.height,
		sword->rad,
		player->pos.x,
		player->pos.y,
		player->boxCollision.width,
		player->boxCollision.height)
		)
	{
		if (!swordenemy->frozen)
		{
			PlayerHitSword();
		}
	}
}

void CheckSwordHitNet()
{
	NetData* net = GetNets();
	SwordData* sword = GetSword();
	SwordEnemyData* swordenemy = GetSwordEnemy();

	float netleft = net->pos.x;
	float netright = net->pos.x + MAP_CHIP_HEIGHT;
	float nettop = net->pos.y;
	float netbottom = net->pos.y + MAP_CHIP_WIDTH;

	float swordleft = sword->pos.x;
	float swordright = sword->pos.x + sword->boxCollision.height;
	float swordtop = sword->pos.y;
	float swordbottom = sword->pos.y + sword->boxCollision.width;

	if (CheckRotRectAndRect(
		sword->pos.x + SWORD_BOXCOLLISION_OFFEST_X + sword->boxCollision.width / 2,
		sword->pos.y + SWORD_BOXCOLLISION_OFFEST_Y + sword->boxCollision.height / 2,
		sword->boxCollision.width,
		sword->boxCollision.height,
		sword->rad,
		net->pos.x,
		net->pos.y,
		MAP_CHIP_WIDTH,
		MAP_CHIP_HEIGHT)
		)
	{
		if (!swordenemy->frozen)
		{
			SwordHitNet();
		}
	}

}

void CheckCollision()
{
	// プレイヤーとマップの当たり判定
	ChceckMapPlayerCollision();
	//通常敵とマップの当たり判定
	CheckMapNomalEnemyCollision();
	//ソード敵とマップの当たり判定
	CheckMapSwordEnemyCollision();
	//通常敵とプレイヤーの当たり判定
//	CheckPlayerHitNomalEnemy();
	//ソード敵とプレイヤーの当たり判定
//	CheckPlayerHitSwordEnemy();
	//通常敵とソード敵の当たり判定 
	CheckNomalEnemyHitSwordEnemy();
	//プレイヤーの撃った弾と通常敵の当たり判定
	CheckPlayerBulletHitNomalEnemy();
	//プレイヤーの撃った弾とソード敵の当たり判定
	CheckPlayerBulletHitSwordEnemy();
	//プレイヤーと剣の当たり判定
//	CheckPlayerHitSword();
	//剣とネットの当たり判定
	CheckSwordHitNet();
	//鍵とプレイ当たり判定
	CheckKeyHitPlayer();
	//プレイヤーとゴールの当たり判定
	CheckGoalHitPlayer();
}