#pragma once
#include "input/Input.h"
#include <2d/Sprite.h>
#include <3d/Camera.h>
#include <KamataEngine.h>

using namespace KamataEngine;

class GameOverScene {
public:
	~GameOverScene();

	void Initialize();
	void Update();
	void Draw();

	bool IsFinished() const { return isFinished_; }
	bool IsRetrySelected() const { return isRetrySelected_; }
	bool IsBackToTitle() const { return isBackToTitle_; }
	void SetResultScore(int score) { resultScore_ = score; }

private:
	KamataEngine::Input* input_ = nullptr;

	bool isFinished_ = false;
	bool isRetrySelected_ = false;
	bool isBackToTitle_ = false;
	int selectedOption_ = 0;
	int resultScore_ = 0;

	uint32_t whiteTexture_ = 0;
	uint32_t optionTexture_ = 0;

	KamataEngine::Sprite* backgroundSprite_ = nullptr;
	KamataEngine::Sprite* retrySprite_ = nullptr;
	KamataEngine::Sprite* cursorSprite_ = nullptr;
};