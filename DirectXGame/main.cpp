#include "GameScene.h"
#include "KamataEngine.h"
#include <Windows.h>

using namespace KamataEngine;

int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {
	KamataEngine::Initialize(L"L4361_ムラタ_トモキ");

	DirectXCommon* dxCommon = DirectXCommon::GetInstance();

	// ゲームシーン生成と初期化
	GameScene* gameScene = new GameScene();
	gameScene->Initialize();

	// メインループ
	while (true) {
		if (KamataEngine::Update()) {
			break;
		}

		// 更新処理
		gameScene->Update();

		dxCommon->PreDraw();

		// 描画処理
		gameScene->Draw();

		dxCommon->PostDraw();
	}

	// 解放処理
	delete gameScene;
	gameScene = nullptr;

	KamataEngine::Finalize();
	return 0;
}