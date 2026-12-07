#define NOMINMAX
#include "TitleScnce.h"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <string>

TitleScnce::~TitleScnce() {
	delete titlemodel_;
	delete titlemodelFont_;
	delete TitleSkydome_;
	delete sprite_;
	delete sprite2_;
	delete sprite3_;
	delete sprite4_;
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

	backgroundGameScene_ = new GameScene();
	backgroundGameScene_->Initialize();
	backgroundGameScene_->SetDemoMode(true); // ★追加：デモモードON（UI非表示＆自機が勝手に動く）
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

		int screenWidth = 1500;
		int slideWidth = screenWidth / kSlideCount;
		float screenCenterX = static_cast<float>(screenWidth) / 2.0f;

		if (transitionTimer_ < kTransitionDuration + kSlideDuration * kSlideCount) {
			for (int i = 0; i < kSlideCount; ++i) {
				float startTime = kSlideDuration * i;
				float slideElapsedTime = transitionTimer_ - startTime;

				if (slideElapsedTime >= 0.0f) {
					float t = (std::min)(slideElapsedTime / kSlideDuration, 1.0f);
					float t_eased = EaseOutQuint(t);

					float startX = -static_cast<float>(slideWidth);
					float totalSlidesWidth = static_cast<float>(slideWidth * kSlideCount);
					float centerStartX = screenCenterX - (totalSlidesWidth / 2.0f);
					float endX_center = centerStartX + static_cast<float>(slideWidth * i);

					float currentX = startX * (1.0f - t_eased) + endX_center * t_eased;
					slideSprites_[i]->SetPosition({currentX, 0.0f});
				}
			}

			float t_total = transitionTimer_ / kTransitionDuration;

			if (sprite2_) {
				float startY = sprite2_->GetPosition().y;
				float endY = -static_cast<float>(720);
				float t_eased = EaseOutQuint(t_total);

				float currentY = startY * (1.0f - t_eased) + endY * t_eased;
				sprite2_->SetPosition({sprite2_->GetPosition().x, currentY});
			}

			if (sprite3_) {
				sprite3_->SetColor({1.0f, 1.0f, 1.0f, (std::max)(0.0f, 1.0f - t_total)});
			}

		} else {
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
	}

	KamataEngine::Sprite::PostDraw();
}