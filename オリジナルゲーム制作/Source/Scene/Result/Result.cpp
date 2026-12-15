#include "DxLib.h"
#include "Result.h"
#include "../../BackGround/BackGround.h"
#include "../../Input/Input.h"
#include "../../Scene/SceneManager.h"

// 自動遷移までの待機時間
#define WAIT_TIMER		(300)

// 待機時間タイマー
int g_ResultWaitTimer = 0;

//リザルト画面の画像ハンドル
int g_ResultHandle = 0;

void InitResultScene()
{
	// 背景初期化
	InitBackGround();

	// タイマー初期化
	g_ResultWaitTimer = 0;
}

void LoadResultScene()
{
	// 背景ロード
	LoadBackGround("Data/Title/TitleBG.png", BACK_GROUND_LAYER_1);
	// 背景スクロール
	SetBackGroundMove(0.0f, 0.0f, BACK_GROUND_LAYER_1);
}

void StartResultScene()
{
	// 待機タイマーをセット
	g_ResultWaitTimer = WAIT_TIMER;
}

void StepResultScene()
{
	// 背景ステップ
	StepBackGround();
	// タイマーをカウントダウン
	g_ResultWaitTimer--;
}

void UpdateResultScene()
{
	// 背景更新
	UpdateBackGround();

	// タイマーが0もしくはZキーでタイトルに戻る
	if (g_ResultWaitTimer <= 0 || IsTriggerKey(KEY_Z))
	{
		ChangeScene(SCENE_PLAY);
	}
}

void DrawResultScene()
{
	// 背景描画
	DrawBackGround();

	// GameOver文字画像描画
	DrawGraph(500, 350, g_ResultHandle, TRUE);
}

void FinResultScene()
{
	// 背景終了
	FinBackGround();

	// 文字画像削除
	DeleteGraph(g_ResultHandle);
}
