#include "Key.h"
#include "../Camera/Camera.h"
#include "../Player/Player.h"
#include "../Collision/Collision.h"

KeyData g_Key[BLOCK_MAX] = { 0 };
int g_KeyHandle[BLOCK_TYPE_MAX] = { 0 };

void InitKey()
{
	KeyData* key = g_Key;
	for (int i = 0; i < BLOCK_MAX; i++, key++)
	{
		key->active = false;
		key->pos = VGet(0.0f, 0.0f, 0.0f);
		key->type = MAP_CHIP_NONE;
	}
}

void LoadKey()
{
	g_KeyHandle[KEY] = LoadGraph("Data/Map/Key.png");
}

void StartKey()
{

}

void StepKey()
{

}

void DrawKey()
{
	// スクロールのためカメラを取得
	CameraData camera = GetCamera();
	KeyData* key = g_Key;
	
	for (int i = 0; i < BLOCK_MAX; i++, key++)
	{
		float imageWidth = 20;
		float imageHeight = 43;
		float drawKeyX = key->pos.x + (MAP_CHIP_WIDTH / 2.0f) - (imageWidth / 2.0f);
		float drawKeyY = key->pos.y + MAP_CHIP_HEIGHT - imageHeight;
		if (key->active)
		{
			DrawGraph((int)(drawKeyX), (int)(drawKeyY), key->handle, TRUE);
		}
	}
}

void FinKey()
{

}

KeyData* CreateKey(MapChipType type, VECTOR pos)
{
	// 未使用のブロックを探す
	KeyData* key = g_Key;
	for (int i = 0; i < BLOCK_MAX; i++, key++)
	{
		if (!key->active)
		{
			// ブロック生成
			key->active = true;
			key->handle = g_KeyHandle[type];
			key->pos = pos;
			key->type = type;
			return key;
		}
	}

	return nullptr;
}

KeyData* GetKey()
{
	return g_Key;
}

void CheckKeyHitPlayer()
{
	KeyData* key = g_Key;
	PlayerData* player = GetPlayer();

	for (int i = 0; i < BLOCK_MAX; i++, key++)
	{
		if (key->active)
		{
			if (CheckSquareSquare(
				key->pos.x,
				key->pos.y,
				MAP_CHIP_WIDTH,
				MAP_CHIP_HEIGHT,
				player->pos.x,
				player->pos.y,
				player->boxCollision.width,
				player->boxCollision.height)
				)
			{
				key->active = false;
				player->hasKey++;
			}
		}
	}
}
