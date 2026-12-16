#pragma once
#include "DxLib.h"

#define BLOCK_MAX 1024
#define MAP_CHIP_X_NUM (64)
#define MAP_CHIP_Y_NUM (18)
#define MAP_CHIP_WIDTH (50.0f)
#define MAP_CHIP_HEIGHT (50.0f)

enum MapChipType
{
	MAP_CHIP_NONE,
	NORMAL_BLOCK,
	NET,
	BREAK_BLOCK,
	KEY,
	GOAL,
	ENEMY_NORMAL_POSITION = 10,
	ENEMY_SWORD_POSITION,
	ENEMY_MIRROR_POSITION,
	BLOCK_TYPE_MAX,
};

struct BlockData
{
	bool active;
	int handle;
	MapChipType type;
	VECTOR pos;
};

struct BreakBlockData
{
	bool active;
	int handle;
	MapChipType type;
	VECTOR pos;
};

struct NetData
{
	bool active;
	int handle;
	MapChipType type;
	VECTOR pos;
};

struct GoalData
{
	bool active;
	int handle;
	MapChipType type;
	VECTOR pos;
};

struct KeyData
{
	bool active;
	int handle;
	MapChipType type;
	VECTOR pos;
};

struct MapChipData
{
	int mapChip;
	BlockData* data;
	BreakBlockData* Bdata;
	NetData* Ndata;
	GoalData* Gdata;
	KeyData* Kdata;
};
