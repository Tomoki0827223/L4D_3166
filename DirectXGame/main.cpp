#include "KamataEngine.h"
#include <Windows.h>

using namespace KamataEngine;

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// 初期化処理
	KamataEngine::Initialize(L"L4361_ムラタ_トモキ");

	DirectXCommon* dxCommon = DirectXCommon::GetInstance();

	// メインループ
	while (true) {


		if (KamataEngine::Update()) {
			break;
		}

		dxCommon->PreDraw();

		dxCommon->PostDraw();
	}

	KamataEngine::Finalize();
	return 0;
}