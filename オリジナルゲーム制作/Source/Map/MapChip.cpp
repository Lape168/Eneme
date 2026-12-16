#include "MapChip.h"
#include "DxLib.h"
#include "../GameSetting/GameSetting.h"
#include "MapParameter.h"
#include "Block.h"
#include "BreakBlock.h"
#include "Net.h"
#include "Goal.h"
#include "Key.h"
#include "../Enemy/NomalEnemy.h"
#include "../Enemy/SwordEnemy.h"
#include "../Enemy/MirrorEnemy.h"

MapChipData g_MapChip[MAP_CHIP_Y_NUM][MAP_CHIP_X_NUM] = { 0 };

//ステージのカウント
int LoadCount = 1;

void LoadMapChipData()
{
	char path1[32] = "Data/Map/Map";
	char path2[32] = ".bin";

	sprintf_s(path1, "%s%d%s", path1, LoadCount, path2);

	FILE* fp;
	if (fopen_s(&fp, path1, "rb") != 0)return;

	LoadCount++;

	for (int i = 0; i < MAP_CHIP_Y_NUM; i++)
	{
		for (int j = 0; j < MAP_CHIP_X_NUM; j++)
		{
			//マップ情報は1バイトずつ保存されているので、
			//fgetc関数でちょうど1バイト取得できる
			int map = fgetc(fp);
			g_MapChip[i][j].mapChip = map;
		}
	}
}

void CreateMap()
{
	for (int i = 0; i < MAP_CHIP_Y_NUM; i++)
	{
		for (int j = 0; j < MAP_CHIP_X_NUM; j++)
		{
			//マップチップに合わせてブロックを生成
			MapChipType type = (MapChipType)g_MapChip[i][j].mapChip;

			//MAP_CHIP_NONEの場合は何もしない
			if (type == MAP_CHIP_NONE) continue;

			//インデックスから座標を計算
			VECTOR pos = VGet(j * MAP_CHIP_WIDTH, i * MAP_CHIP_HEIGHT, 0.0f);

			//生成したブロックはMapChipDataで参照しておく
			switch (type)
			{
			case NORMAL_BLOCK:
				g_MapChip[i][j].data = CreateBlock(type, pos);
				break;
			case BREAK_BLOCK:
				g_MapChip[i][j].Bdata = CreateBreakBlock(type, pos);
				break;
			case NET:
				g_MapChip[i][j].Ndata = CreateNet(type, pos);
				break;
			case GOAL:
				g_MapChip[i][j].Gdata = CreateGoal(type, pos);
				break;
			case KEY:
				g_MapChip[i][j].Kdata = CreateKey(type, pos);
				break;
			case ENEMY_NORMAL_POSITION:
				CreateNomalEnemy(pos);
				break;
			case ENEMY_SWORD_POSITION:
				CreateSwordEnemy(pos);
				break;
			case ENEMY_MIRROR_POSITION:
				CreateMirrorEnemy(pos);
				break;
			}
		}
	}
}

MapChipData GetMapChipData(int x, int y)
{
	return g_MapChip[y][x];
}
