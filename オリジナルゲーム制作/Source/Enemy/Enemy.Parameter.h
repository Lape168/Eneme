#pragma once
#include "DxLib.h"
#include "../Collision/Collision.h"

enum EnemyType
{
	NOMAL,
	SWORD,
	MIRROR,
};

struct EnemyData
{
	bool active;
	bool isTurn;
	bool isAir;
	bool frozen;
	int handle;
	float frozenTime;
	float flozenInterval;
	VECTOR pos;
	VECTOR move;
	BoxCollision boxCollision;

	bool isMirror;
	bool isSword;
};


struct EnemyMotion
{
	int walkR;									//右方向の移動
	int jump_upR;								//右方向のジャンプの上り
	int jump_fallR;								//右方向のジャンプの下り
	int walkL;									//左方向の移動
	int jump_upL;								//左方向のジャンプの上り
	int jump_fallL;								//左方向のジャンプの下り
	int frozenR;								//右方向の凍ったとき
	int frozenL;								//左方向の凍ったとき
};

struct SwordEnemyMotion
{
	int walkR;									//右方向の移動
	int jump_upR;								//右方向のジャンプの上り
	int jump_fallR;								//右方向のジャンプの下り
	int walkL;									//左方向の移動
	int jump_upL;								//左方向のジャンプの上り
	int jump_fallL;								//左方向のジャンプの下り
	int frozenR;								//右方向の凍ったとき
	int frozenL;								//左方向の凍ったとき
};

struct MirrorEnemyMotion
{
	int walkR;									//右方向の移動
	int jump_upR;								//右方向のジャンプの上り
	int jump_fallR;								//右方向のジャンプの下り
	int walkL;									//左方向の移動
	int jump_upL;								//左方向のジャンプの上り
	int jump_fallL;								//左方向のジャンプの下り
	int frozenR;								//右方向の凍ったとき
	int frozenL;								//左方向の凍ったとき
};