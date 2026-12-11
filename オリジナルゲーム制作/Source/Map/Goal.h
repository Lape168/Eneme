#pragma once
#include "MapParameter.h"

void InitGoal();
void LoadGoal();
void StartGoal();
void StepGoal();
void DrawGoal();
void FinGoal();

GoalData* CreateGoal(MapChipType type, VECTOR pos);
GoalData* GetGoalBlocks();

void CheckGoalHitPlayer();