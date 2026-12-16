#include "Net.h"
#include "../Camera/Camera.h"

NetData g_Nets[BLOCK_MAX] = {0};
int g_NetHandle[BLOCK_TYPE_MAX] = { 0 };

void InitNet()
{
	NetData* net = g_Nets;
	for (int i = 0; i < BLOCK_MAX; i++, net++)
	{
		net->active = false;
		net->pos = VGet(0.0f, 0.0f, 0.0f);
		net->type = MAP_CHIP_NONE;
	}
}

void LoadNet()
{
	g_NetHandle[NET] = LoadGraph("Data/Map/Net.png");
}

void StartNet()
{
}

void StepNet()
{
}

void DrawNet()
{
	// スクロールのためカメラを取得
	CameraData camera = GetCamera();

	NetData* net = g_Nets;
	for (int i = 0; i < BLOCK_MAX; i++, net++)
	{
		if (net->active)
		{
			DrawGraph((int)(net->pos.x - camera.pos.x), (int)(net->pos.y - camera.pos.y), net->handle, TRUE);
		}
	}
}

void FinNet()
{

}

NetData* CreateNet(MapChipType type, VECTOR pos)
{
	// 未使用のブロックを探す
	NetData* net = g_Nets;
	for (int i = 0; i < BLOCK_MAX; i++, net++)
	{
		if (!net->active)
		{
			// ブロック生成
			net->active = true;
			net->handle = g_NetHandle[type];
			net->pos = pos;
			net->type = type;
			return net;
		}
	}

	return nullptr;
}

NetData* GetNets()
{
	return g_Nets;
}
