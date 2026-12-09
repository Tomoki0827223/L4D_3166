#pragma once
#include "input/Input.h"
#include <2d/Sprite.h>
#include <3d/Camera.h>
#include <KamataEngine.h>
#include <cstdint>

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
	int resultScore_ = 0;

	uint32_t gameOverTexture_ = 0;
	KamataEngine::Sprite* gameOverSprite_ = nullptr;
};
