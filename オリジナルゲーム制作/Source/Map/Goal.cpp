#include "Goal.h"
#include "../Camera/Camera.h"
#include "../Player/Player.h"
#include "../Scene/SceneManager.h"

GoalData g_Goal[BLOCK_MAX] = { 0 };
int g_GoalHandle[BLOCK_TYPE_MAX] = { 0 };

void InitGoal()
{
	GoalData* goal = g_Goal;
	for (int i = 0; i < BLOCK_MAX; i++, goal++)
	{
		goal->active = false;
		goal->pos = VGet(0.0f, 0.0f, 0.0f);
		goal->type = MAP_CHIP_NONE;
	}
}

void LoadGoal()
{
	g_GoalHandle[GOAL] = LoadGraph("Data/Map/Goal.png");
}

void StartGoal()
{

}

void StepGoal()
{

}

void DrawGoal()
{
	// スクロールのためカメラを取得
	CameraData camera = GetCamera();

	GoalData* goal = g_Goal;
	for (int i = 0; i < BLOCK_MAX; i++, goal++)
	{
		if (goal->active)
		{
			DrawGraph((int)(goal->pos.x - camera.pos.x), (int)(goal->pos.y - camera.pos.y), goal->handle, TRUE);
		}
	}
}

void FinGoal()
{
}

GoalData* CreateGoal(MapChipType type, VECTOR pos)
{
	// 未使用のブロックを探す
	GoalData* goal = g_Goal;
	for (int i = 0; i < BLOCK_MAX; i++, goal++)
	{
		if (!goal->active)
		{
			// ブロック生成
			goal->active = true;
			goal->handle = g_GoalHandle[type];
			goal->pos = pos;
			goal->type = type;
			return goal;
		}
	}

	return nullptr;
}

GoalData* GetGoalBlocks()
{
	return g_Goal;
}

void CheckGoalHitPlayer()
{
	GoalData* goal = g_Goal;
	PlayerData* player = GetPlayer();

	for (int i = 0; i < BLOCK_MAX; i++, goal++)
	{
		if (player->hasKey >= 1)
		{
			if (goal->active)
			{
				if (CheckSquareSquare(
					goal->pos.x,
					goal->pos.y,
					MAP_CHIP_WIDTH,
					MAP_CHIP_HEIGHT,
					player->pos.x,
					player->pos.y,
					player->boxCollision.width,
					player->boxCollision.height)
					)
				{
					ChangeScene(SCENE_RESULT);
				}
			}
		}
	}
}
