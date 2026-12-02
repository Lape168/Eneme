#pragma once
#include "MapParameter.h"

void InitNet();
void LoadNet();
void StartNet();
void StepNet();
void DrawNet();
void FinNet();

NetData* CreateNet(MapChipType type, VECTOR pos);
NetData* GetNets();