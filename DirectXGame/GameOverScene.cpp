#include "GameOverScene.h"
#include <KamataEngine.h>
#include <cstdint>

using namespace KamataEngine;

const float kWindowWidth = 1280.0f;
const float kWindowHeight = 720.0f;

GameOverScene::~GameOverScene() {
	if (backgroundSprite_) {
		delete backgroundSprite_;
		backgroundSprite_ = nullptr;
	}
	if (retrySprite_) {
		delete retrySprite_;
		retrySprite_ = nullptr;
	}
	if (cursorSprite_) {
		delete cursorSprite_;
		cursorSprite_ = nullptr;
	}
}

void GameOverScene::Initialize() {
	input_ = KamataEngine::Input::GetInstance();
	isFinished_ = false;
	isRetrySelected_ = false;
	isBackToTitle_ = false;
	selectedOption_ = 0;

	whiteTexture_ = KamataEngine::TextureManager::Load("white1x1.png");
	optionTexture_ = KamataEngine::TextureManager::Load("R.png");

	backgroundSprite_ = KamataEngine::Sprite::Create(whiteTexture_, {0, 0});
	if (backgroundSprite_) {
		backgroundSprite_->SetSize({kWindowWidth, kWindowHeight});
		backgroundSprite_->SetColor({0.1f, 0.1f, 0.1f, 0.8f});
	}

	const Vector2 kOptionSize = {300.0f, 60.0f};
	const Vector2 kCenterPos = {kWindowWidth / 2.0f, kWindowHeight / 2.0f};

	Vector2 retryPos = {kCenterPos.x - kOptionSize.x / 2.0f, kCenterPos.y + 50.0f};
	retrySprite_ = KamataEngine::Sprite::Create(optionTexture_, retryPos);
	if (retrySprite_) {
		retrySprite_->SetSize(kOptionSize);
		retrySprite_->SetColor({0.2f, 0.2f, 0.2f, 1.0f});
	}

	cursorSprite_ = KamataEngine::Sprite::Create(whiteTexture_, {0, 0});
	if (cursorSprite_) {
		cursorSprite_->SetSize({kOptionSize.x + 20.0f, kOptionSize.y + 10.0f});
		cursorSprite_->SetColor({1.0f, 1.0f, 0.0f, 0.5f});
	}
}

void GameOverScene::Update() {
	if (isFinished_) {
		return;
	}

	XINPUT_STATE joyState;
	bool hasJoy = input_->GetJoystickState(0, joyState);

	// Spaceキーでタイトルへ戻る
	if (input_->TriggerKey(DIK_SPACE)) {
		isBackToTitle_ = true;
		isRetrySelected_ = false;
		isFinished_ = true;
		return;
	}

	// Enterキー または Aボタンでリトライ
	bool retryTrigger = input_->TriggerKey(DIK_RETURN);
	if (hasJoy && (joyState.Gamepad.wButtons & XINPUT_GAMEPAD_A)) {
		retryTrigger = true;
	}

	if (retryTrigger) {
		isRetrySelected_ = true;
		isBackToTitle_ = false;
		isFinished_ = true;
		return;
	}

	Sprite* targetSprite = retrySprite_;
	if (targetSprite && cursorSprite_) {
		Vector2 targetCenter = targetSprite->GetPosition();
		Vector2 targetSize = targetSprite->GetSize();
		Vector2 cursorSize = cursorSprite_->GetSize();

		Vector2 targetCenterPos = {targetCenter.x + targetSize.x / 2.0f, targetCenter.y + targetSize.y / 2.0f};
		Vector2 cursorDrawPos = {targetCenterPos.x - cursorSize.x / 2.0f, targetCenterPos.y - cursorSize.y / 2.0f};

		cursorSprite_->SetPosition(cursorDrawPos);
	}
}

void GameOverScene::Draw() {
	Sprite::PreDraw();

	if (backgroundSprite_) {
		backgroundSprite_->Draw();
	}
	if (retrySprite_) {
		retrySprite_->Draw();
	}
	if (cursorSprite_) {
		cursorSprite_->Draw();
	}

	Sprite::PostDraw();
}