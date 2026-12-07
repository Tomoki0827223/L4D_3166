#include "GameOverScene.h"
#include "GameScene.h"
#include "KamataEngine.h"
#include "TitleScnce.h"
#include "TutorialScene.h"
#include <Windows.h>

using namespace KamataEngine;

namespace {
enum class Scene {
	kTitle,
	kTutorial,
	kGame,
	kGameOver,
};
} // namespace

int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {
	KamataEngine::Initialize(L"L4361_シューティングサバイバー");

	DirectXCommon* dxCommon = DirectXCommon::GetInstance();


	Scene currentScene = Scene::kTitle;


	TitleScnce* titleScene = new TitleScnce();
	titleScene->Initialize();

	TutorialScene* tutorialScene = nullptr;
	GameScene* gameScene = nullptr;
	GameOverScene* gameOverScene = nullptr;

	while (true) {
		if (KamataEngine::Update()) {
			break;
		}

		switch (currentScene) {
		case Scene::kTitle:
			titleScene->Update();
			if (titleScene->IsSelectFinished()) {
				delete titleScene;
				titleScene = nullptr;

				tutorialScene = new TutorialScene();
				tutorialScene->Initialize();
				currentScene = Scene::kTutorial;
			}
			break;

		case Scene::kTutorial:
			tutorialScene->Update();
			if (tutorialScene->IsBackToTitle()) {
				delete tutorialScene;
				tutorialScene = nullptr;

				titleScene = new TitleScnce();
				titleScene->Initialize();
				currentScene = Scene::kTitle;
			} else if (tutorialScene->IsFinished()) {
				delete tutorialScene;
				tutorialScene = nullptr;

				gameScene = new GameScene();
				gameScene->Initialize();
				currentScene = Scene::kGame;
			}
			break;

		case Scene::kGame:
			gameScene->Update();
			if (gameScene->IsGameOver()) {
				int finalScore = gameScene->GetScore();
				delete gameScene;
				gameScene = nullptr;

				gameOverScene = new GameOverScene();
				gameOverScene->Initialize();
				gameOverScene->SetResultScore(finalScore);
				currentScene = Scene::kGameOver;
			}
			break;

		case Scene::kGameOver:
			gameOverScene->Update();
			if (gameOverScene->IsFinished()) {
				bool backToTitle = gameOverScene->IsBackToTitle();
				delete gameOverScene;
				gameOverScene = nullptr;

				if (backToTitle) {
					titleScene = new TitleScnce();
					titleScene->Initialize();
					currentScene = Scene::kTitle;
				} else {
					gameScene = new GameScene();
					gameScene->Initialize();
					currentScene = Scene::kGame;
				}
			}
			break;
		}

		dxCommon->PreDraw();

		switch (currentScene) {
		case Scene::kTitle:
			if (titleScene) {
				titleScene->Draw();
			}
			break;
		case Scene::kTutorial:
			if (tutorialScene) {
				tutorialScene->Draw();
			}
			break;
		case Scene::kGame:
			if (gameScene) {
				gameScene->Draw();
			}
			break;
		case Scene::kGameOver:
			if (gameOverScene) {
				gameOverScene->Draw();
			}
			break;
		}

		dxCommon->PostDraw();
	}

	delete titleScene;
	delete tutorialScene;
	delete gameScene;
	delete gameOverScene;

	KamataEngine::Finalize();
	return 0;
}