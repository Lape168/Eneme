#include "Key.h"
#include "../Camera/Camera.h"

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
		if (key->active)
		{
			DrawGraph((int)(key->pos.x - camera.pos.x), (int)(key->pos.y - camera.pos.y), key->handle, TRUE);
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
