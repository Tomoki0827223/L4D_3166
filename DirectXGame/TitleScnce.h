#pragma once
#include "GameScene.h"
#include "input/Input.h"
#include <2d/Sprite.h>
#include <3d/Camera.h>
#include <3d/Model.h>
#include <3d/WorldTransform.h>
#include <KamataEngine.h>
#include <audio/Audio.h>
#include <vector>
#include "SE.h"

inline float EaseOutQuint(float t) { return 1.0f - powf(1.0f - t, 5.0f); }

class TitleScnce {
public:
	~TitleScnce();

	void Initialize();
	void Update();
	void Draw();

	bool IsSelectFinished() const { return isFinished_; }
	bool IsGameFinished() const { return isGameFinished_; }

	size_t currentSpriteIndex = 0;
	std::vector<KamataEngine::Sprite*> sprites;

	void InitializeSprites();

private:
	enum class State { TitleScreen, Transition, Finished };

	State state_ = State::TitleScreen;

	static inline const float kTransitionDuration = 60.0f;
	float transitionTimer_ = 0.0f;

	static inline const float kWalkMotionAngleStart = 5.0f;
	static inline const float kWalkMotionAngleEnd = -5.0f;
	static inline const float kWalklMotionTime = 1.0f;
	float Timer_ = 0.0f;

	bool isFinished_ = false;
	bool isGameFinished_ = false;
	KamataEngine::DirectXCommon* dxCommon_ = nullptr;
	KamataEngine::WorldTransform titleWorldTransform_;
	KamataEngine::WorldTransform titleWorldTransformFont_;
	KamataEngine::WorldTransform titleskydome;
	KamataEngine::Camera Camera_;
	KamataEngine::Model* titlemodel_ = nullptr;
	KamataEngine::Model* titlemodelFont_ = nullptr;
	KamataEngine::Model* TitleSkydome_ = nullptr;
	uint32_t textureHandle_ = 0;
	KamataEngine::Sprite* sprite_ = nullptr;
	uint32_t textureHandle2_ = 0;
	KamataEngine::Sprite* sprite2_ = nullptr;
	uint32_t textureHandle3_ = 0;
	KamataEngine::Sprite* sprite3_ = nullptr;
	uint32_t textureHandle4_ = 0;
	KamataEngine::Sprite* sprite4_ = nullptr;

	KamataEngine::Model* modelSkydome_ = nullptr;

	KamataEngine::Input* input_ = nullptr;
	KamataEngine::Audio* audio_ = nullptr;

	uint32_t TitleSEHandle_ = 0;
	uint32_t TitleSEHandle2_ = 0;
	uint32_t TitleSEHandle3_ = 0;
	uint32_t voiceHandle_ = 0;
	uint32_t voiceHandle2_ = 0;

	static inline const int kSlideCount = 5;
	static inline const float kSlideDuration = 30.0f;

	uint32_t slideTextureHandle_[kSlideCount] = {0};
	KamataEngine::Sprite* slideSprites_[kSlideCount] = {nullptr};

	GameScene* backgroundGameScene_ = nullptr;
	GameSeHandles seHandles_;

	KamataEngine::Sprite* shutterTopSprite_ = nullptr;
	KamataEngine::Sprite* shutterBottomSprite_ = nullptr;
	static inline const float kShutterCloseDuration = 16.0f;
};