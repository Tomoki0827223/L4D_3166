#define NOMINMAX
#include "TitleScnce.h"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <string>

TitleScnce::~TitleScnce() {

	if (backgroundGameScene_) {
		backgroundGameScene_->StopBgm();
	}
	delete titlemodel_;

	delete titlemodel_;
	delete titlemodelFont_;
	delete TitleSkydome_;
	delete sprite_;
	delete sprite2_;
	delete sprite3_;
	delete sprite4_;
	delete shutterTopSprite_;
	delete shutterBottomSprite_;
	delete backgroundGameScene_;

	for (int i = 0; i < kSlideCount; ++i) {
		delete slideSprites_[i];
	}
}

void TitleScnce::Initialize() {
	dxCommon_ = KamataEngine::DirectXCommon::GetInstance();
	input_ = KamataEngine::Input::GetInstance();
	audio_ = KamataEngine::Audio::GetInstance();

	textureHandle_ = KamataEngine::TextureManager::Load("Title/Title1.png");
	sprite_ = KamataEngine::Sprite::Create(textureHandle_, {0, 0});

	textureHandle2_ = KamataEngine::TextureManager::Load("Title/ShotGame.png");
	sprite2_ = KamataEngine::Sprite::Create(textureHandle2_, {0, 0});

	textureHandle3_ = KamataEngine::TextureManager::Load("Title/HitEnter.png");
	sprite3_ = KamataEngine::Sprite::Create(textureHandle3_, {0, 0});

	uint32_t whiteTextureHandle = KamataEngine::TextureManager::Load("white1x1.png");

	seHandles_.Load(audio_);

	titleskydome.Initialize();
	Camera_.Initialize();

	Timer_ = 0.0f;

	state_ = State::TitleScreen;
	isFinished_ = false;
	isGameFinished_ = false;

	titleWorldTransform_.translation_ = {0.0f, 0.0f, 0.0f};
	titleWorldTransformFont_.translation_ = {0.0f, 0.0f, 0.0f};
	titleskydome.translation_ = {0.0f, 0.0f, 0.0f};

	if (sprite2_) {
		sprite2_->SetPosition({0, -static_cast<float>(1280)});
	}

	InitializeSprites();

	int screenWidth = 1280;
	int screenHeight = 720;
	int slideWidth = screenWidth / kSlideCount;

	for (int i = 0; i < kSlideCount; ++i) {
		std::string filename = "Transition/Slide" + std::to_string(i) + ".png";
		slideTextureHandle_[i] = KamataEngine::TextureManager::Load(filename.c_str());

		slideSprites_[i] = KamataEngine::Sprite::Create(slideTextureHandle_[i], {-static_cast<float>(slideWidth), 0.0f}, {static_cast<float>(slideWidth), static_cast<float>(screenHeight)});

		slideSprites_[i]->SetAnchorPoint({0.0f, 0.0f});
		slideSprites_[i]->SetColor({1.0f, 1.0f, 1.0f, 1.0f});
	}

	const float kScreenW = 1280.0f;
	const float kScreenH = 720.0f;
	const float kHalfH = kScreenH * 0.5f;

	shutterTopSprite_ = KamataEngine::Sprite::Create(whiteTextureHandle, {0.0f, -kHalfH}, {kScreenW, kHalfH});
	if (shutterTopSprite_) {
		shutterTopSprite_->SetAnchorPoint({0.0f, 0.0f});
		shutterTopSprite_->SetColor({0.0f, 0.0f, 0.0f, 1.0f});
	}

	shutterBottomSprite_ = KamataEngine::Sprite::Create(whiteTextureHandle, {0.0f, kScreenH}, {kScreenW, kHalfH});
	if (shutterBottomSprite_) {
		shutterBottomSprite_->SetAnchorPoint({0.0f, 0.0f});
		shutterBottomSprite_->SetColor({0.0f, 0.0f, 0.0f, 1.0f});
	}

	backgroundGameScene_ = new GameScene();
	backgroundGameScene_->SetDemoMode(true);
	backgroundGameScene_->Initialize();
	backgroundGameScene_->StopBgm();
}

void TitleScnce::InitializeSprites() {
	sprites.push_back(sprite_);
	sprites.push_back(sprite2_);
	sprites.push_back(sprite3_);
	sprites.push_back(sprite4_);
}

void TitleScnce::Update() {
	Timer_ += 1.0f;

	XINPUT_STATE joyState;
	bool hasJoy = input_->GetJoystickState(0, joyState);

	if (backgroundGameScene_) {
		backgroundGameScene_->Update();
	}

	switch (state_) {

	case State::TitleScreen: {
		bool startTrigger = input_->TriggerKey(DIK_RETURN);
		if (hasJoy && (joyState.Gamepad.wButtons & XINPUT_GAMEPAD_A)) {
			startTrigger = true;
		}

		if (startTrigger) {
			audio_->PlayWave(seHandles_.enter, false);
			state_ = State::Transition;
			transitionTimer_ = 0.0f;
		}

		if (sprite2_) {
			auto pos = sprite2_->GetPosition();
			float targetY = 0.0f;
			float speed = 20.0f;
			if (pos.y < targetY) {
				pos.y += speed;
				if (pos.y > targetY) {
					pos.y = targetY;
				}
				sprite2_->SetPosition(pos);
			}
		}
	} break;

	case State::Transition: {
		transitionTimer_ += 1.0f;

		const float screenHeight = 720.0f;
		const float halfHeight = screenHeight * 0.5f;
		float t = std::clamp(transitionTimer_ / kShutterCloseDuration, 0.0f, 1.0f);
		float t_eased = EaseOutQuint(t);

		// 上シャッター：-360 → 0
		if (shutterTopSprite_) {
			float topY = -halfHeight + halfHeight * t_eased;
			shutterTopSprite_->SetPosition({0.0f, topY});
		}

		// 下シャッター：720 → 360
		if (shutterBottomSprite_) {
			float bottomY = screenHeight - halfHeight * t_eased;
			shutterBottomSprite_->SetPosition({0.0f, bottomY});
		}

		if (sprite2_) {
			float logoY = -screenHeight * (t_eased * 0.6f);
			sprite2_->SetPosition({sprite2_->GetPosition().x, logoY});
		}
		if (sprite3_) {
			sprite3_->SetColor({1.0f, 1.0f, 1.0f, std::max(0.0f, 1.0f - t * 2.0f)});
		}

		if (t >= 1.0f) {
			state_ = State::Finished;
			isFinished_ = true;
		}
	} break;

	case State::Finished:
		break;
	}
}

void TitleScnce::Draw() {
	ID3D12GraphicsCommandList* commandList = dxCommon_->GetCommandList();

	if (backgroundGameScene_) {
		backgroundGameScene_->Draw();
	}

	KamataEngine::Sprite::PreDraw(commandList);

	if (sprite2_) {
		sprite2_->Draw();
	}

	if (state_ == State::TitleScreen) {
		if (sprite3_ && static_cast<int>(Timer_) % 60 < 30) {
			sprite3_->SetPosition({0, 0});
			sprite3_->Draw();
		}
	} else if (state_ == State::Transition) {
		if (sprite3_) {
			sprite3_->SetPosition({0, 0});
			sprite3_->Draw();
		}
	}

	if (state_ == State::Transition) {
		for (int i = 0; i < kSlideCount; ++i) {
			if (slideSprites_[i]) {
				slideSprites_[i]->Draw();
			}
		}
		if (shutterTopSprite_) {
			shutterTopSprite_->Draw();
		}
		if (shutterBottomSprite_) {
			shutterBottomSprite_->Draw();
		}
	}

	KamataEngine::Sprite::PostDraw();
}