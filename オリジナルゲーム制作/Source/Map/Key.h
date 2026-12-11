#pragma once
#include "MapParameter.h"

void InitKey();
void LoadKey();
void StartKey();
void StepKey();
void DrawKey();
void FinKey();

KeyData* CreateKey(MapChipType type, VECTOR pos);
KeyData* GetKey();

void CheckKeyHitPlayer();