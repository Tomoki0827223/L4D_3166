#include "GameOverScene.h"
#include <KamataEngine.h>

using namespace KamataEngine;

namespace {
constexpr float kWindowWidth = 1280.0f;
constexpr float kWindowHeight = 720.0f;
} // namespace

GameOverScene::~GameOverScene() {
	delete gameOverSprite_;
	gameOverSprite_ = nullptr;
}

void GameOverScene::Initialize() {
	input_ = KamataEngine::Input::GetInstance();
	isFinished_ = false;
	isRetrySelected_ = false;
	isBackToTitle_ = false;

	gameOverTexture_ = KamataEngine::TextureManager::Load("gameover.png");
	gameOverSprite_ = KamataEngine::Sprite::Create(gameOverTexture_, {0.0f, 0.0f});
	if (gameOverSprite_) {
		gameOverSprite_->SetSize({kWindowWidth, kWindowHeight});
		gameOverSprite_->SetColor({1.0f, 1.0f, 1.0f, 1.0f});
	}
}

void GameOverScene::Update() {
	if (isFinished_) {
		return;
	}

	XINPUT_STATE joyState{};
	bool hasJoy = input_->GetJoystickState(0, joyState);

	// Aボタン または スペースキーでやり直し（リトライ）
	bool retryTrigger = input_->TriggerKey(DIK_SPACE);
	if (hasJoy && (joyState.Gamepad.wButtons & XINPUT_GAMEPAD_A)) {
		retryTrigger = true;
	}

	if (retryTrigger) {
		isRetrySelected_ = true;
		isBackToTitle_ = false;
		isFinished_ = true;
		return;
	}

	// Bボタン または Enterキーでタイトルに戻る
	bool titleTrigger = input_->TriggerKey(DIK_RETURN);
	if (hasJoy && (joyState.Gamepad.wButtons & XINPUT_GAMEPAD_B)) {
		titleTrigger = true;
	}

	if (titleTrigger) {
		isBackToTitle_ = true;
		isRetrySelected_ = false;
		isFinished_ = true;
		return;
	}
}

void GameOverScene::Draw() {
	Sprite::PreDraw();

	if (gameOverSprite_) {
		gameOverSprite_->Draw();
	}

	Sprite::PostDraw();
}
