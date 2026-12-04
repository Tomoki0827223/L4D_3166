#include "GameScene.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace KamataEngine;

GameScene::GameScene() {}

GameScene::~GameScene() {
	bullets_.clear();
	enemies_.clear();
	delete model_;
	model_ = nullptr;
}

void GameScene::Initialize() {
	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	playerX_ = 200.0f;
	playerY_ = 360.0f;
	hp_ = 3;
	score_ = 0;
	currentSkill_ = SkillType::kNone;
	skillGauge_ = 0;
	spawnTimer_ = 0;
	shotCooldown_ = 0;

	bullets_.clear();
	enemies_.clear();

	camera_.Initialize();

	worldTransform_.Initialize();
	worldTransform_.translation_ = {0.0f, 0.0f, 0.0f};

	// モデルはすべて cube に統一
	delete model_;
	model_ = Model::CreateFromOBJ("cube");
}

void GameScene::SyncWorldTransform(WorldTransform& wt, float x, float y, float scale) {
	wt.translation_.x = (x - 640.0f) * 0.03f;
	wt.translation_.y = (360.0f - y) * 0.03f;
	wt.translation_.z = 0.0f;
	wt.scale_ = {scale, scale, scale};
	UpdateWorldTransform(wt);
}

void GameScene::Update() {
	UpdatePlayer();
	UpdateBullets();
	UpdateEnemies();
	CheckAbsorbAndCollisions();

	// 非アクティブになった弾・敵を配列から整理（unique_ptrなのでムーブで安全に削除できる）
	bullets_.erase(std::remove_if(bullets_.begin(), bullets_.end(), [](const Bullet& b) { return !b.isActive; }), bullets_.end());
	enemies_.erase(std::remove_if(enemies_.begin(), enemies_.end(), [](const Enemy& e) { return !e.isActive; }), enemies_.end());

	if (currentSkill_ != SkillType::kNone) {
		skillGauge_--;
		if (skillGauge_ <= 0) {
			currentSkill_ = SkillType::kNone;
			skillGauge_ = 0;
		}
	}

	// 自機の回転と座標同期
	worldTransform_.rotation_.y += 0.02f;
	SyncWorldTransform(worldTransform_, playerX_, playerY_, 1.0f);

	camera_.UpdateMatrix();
}

void GameScene::UpdatePlayer() {
	Input* input = Input::GetInstance();
	float moveSpeed = 8.0f;

	if (input->PushKey(DIK_W) || input->PushKey(DIK_UP)) {
		playerY_ -= moveSpeed;
	}
	if (input->PushKey(DIK_S) || input->PushKey(DIK_DOWN)) {
		playerY_ += moveSpeed;
	}
	if (input->PushKey(DIK_A) || input->PushKey(DIK_LEFT)) {
		playerX_ -= moveSpeed;
	}
	if (input->PushKey(DIK_D) || input->PushKey(DIK_RIGHT)) {
		playerX_ += moveSpeed;
	}

	// 画面内クランプ（1280x720想定）
	if (playerX_ < 40.0f)
		playerX_ = 40.0f;
	if (playerX_ > 1240.0f)
		playerX_ = 1240.0f;
	if (playerY_ < 40.0f)
		playerY_ = 40.0f;
	if (playerY_ > 680.0f)
		playerY_ = 680.0f;

	if (shotCooldown_ > 0) {
		shotCooldown_--;
	}

	// 攻撃ボタン（Zキー または Spaceキー）
	if ((input->PushKey(DIK_Z) || input->PushKey(DIK_SPACE)) && shotCooldown_ <= 0) {
		FireShot();
	}
}

void GameScene::FireShot() {
	shotCooldown_ = 10;

	auto addBullet = [&](float bx, float by, float vx, float vy, float radius) {
		Bullet b;
		b.x = bx;
		b.y = by;
		b.vx = vx;
		b.vy = vy;
		b.radius = radius;
		b.isActive = true;
		b.worldTransform = std::make_unique<WorldTransform>();
		b.worldTransform->Initialize();
		SyncWorldTransform(*b.worldTransform, b.x, b.y, 0.4f);
		bullets_.push_back(std::move(b));
	};

	switch (currentSkill_) {
	case SkillType::kNone: {
		addBullet(playerX_ + 24.0f, playerY_, 14.0f, 0.0f, 8.0f);
		break;
	}
	case SkillType::kSpread: {
		addBullet(playerX_ + 24.0f, playerY_, 13.0f, -2.5f, 8.0f);
		addBullet(playerX_ + 24.0f, playerY_, 14.0f, 0.0f, 8.0f);
		addBullet(playerX_ + 24.0f, playerY_, 13.0f, 2.5f, 8.0f);
		break;
	}
	case SkillType::kBeam: {
		addBullet(playerX_ + 28.0f, playerY_, 22.0f, 0.0f, 16.0f);
		break;
	}
	}
}

void GameScene::UpdateBullets() {
	for (auto& b : bullets_) {
		if (!b.isActive || !b.worldTransform)
			continue;

		b.x += b.vx;
		b.y += b.vy;

		if (b.x > 1320.0f || b.x < -60.0f || b.y < -60.0f || b.y > 780.0f) {
			b.isActive = false;
			continue;
		}

		b.worldTransform->rotation_.z += 0.15f;
		SyncWorldTransform(*b.worldTransform, b.x, b.y, (b.radius >= 15.0f) ? 0.8f : 0.4f);
	}
}

void GameScene::UpdateEnemies() {
	Input* input = Input::GetInstance();
	bool isAbsorbing = input->PushKey(DIK_X) || input->PushKey(DIK_LSHIFT);

	spawnTimer_++;
	if (spawnTimer_ >= 60) {
		spawnTimer_ = 0;
		Enemy e;
		e.x = 1300.0f;
		e.y = 100.0f + static_cast<float>(std::rand() % 520);
		e.vx = -3.5f;
		e.radius = 20.0f;
		e.dropSkill = ((std::rand() % 2) == 0) ? SkillType::kSpread : SkillType::kBeam;
		e.isActive = true;
		e.worldTransform = std::make_unique<WorldTransform>();
		e.worldTransform->Initialize();
		SyncWorldTransform(*e.worldTransform, e.x, e.y, 0.9f);
		enemies_.push_back(std::move(e));
	}

	for (auto& e : enemies_) {
		if (!e.isActive || !e.worldTransform)
			continue;

		float dx = playerX_ - e.x;
		float dy = playerY_ - e.y;
		float distSq = dx * dx + dy * dy;
		float pullRange = 240.0f; // 吸い込みが届く距離

		// 吸い込みキーを押していて範囲内なら自機へ引き寄せる
		if (isAbsorbing && distSq <= pullRange * pullRange && distSq > 1.0f) {
			float dist = std::sqrt(distSq);
			float pullSpeed = 7.0f;
			e.x += (dx / dist) * pullSpeed;
			e.y += (dy / dist) * pullSpeed;
		} else {
			// 通常の左移動
			e.x += e.vx;
		}

		if (e.x < -60.0f) {
			e.isActive = false;
			continue;
		}

		e.worldTransform->rotation_.y -= 0.03f;
		SyncWorldTransform(*e.worldTransform, e.x, e.y, 0.9f);
	}
}

void GameScene::CheckAbsorbAndCollisions() {
	// 1. 弾と敵の当たり判定（撃破＆スコア加算）
	for (auto& b : bullets_) {
		if (!b.isActive)
			continue;
		for (auto& e : enemies_) {
			if (!e.isActive)
				continue;

			float dx = b.x - e.x;
			float dy = b.y - e.y;
			float rSum = b.radius + e.radius;
			if (dx * dx + dy * dy <= rSum * rSum) {
				b.isActive = false;
				e.isActive = false;
				score_ += 100;
				break;
			}
		}
	}

	// 2. 自機と敵の接触（吸い込み中なら能力吸収、そうでなければ被弾）
	bool isAbsorbing = Input::GetInstance()->PushKey(DIK_X) || Input::GetInstance()->PushKey(DIK_LSHIFT);

	for (auto& e : enemies_) {
		if (!e.isActive)
			continue;

		float dx = playerX_ - e.x;
		float dy = playerY_ - e.y;
		float rSum = playerRadius_ + e.radius + (isAbsorbing ? 12.0f : 0.0f);

		if (dx * dx + dy * dy <= rSum * rSum) {
			e.isActive = false;
			if (isAbsorbing) {
				currentSkill_ = e.dropSkill;
				skillGauge_ = 300; // 約5秒（60fps想定）
				score_ += 50;
			} else {
				hp_--;
			}
		}
	}
}

void GameScene::Draw() {
	if (model_ == nullptr) {
		return;
	}

	KamataEngine::Model::PreDraw();

	model_->Draw(worldTransform_, camera_);

	for (const auto& b : bullets_) {
		if (b.isActive && b.worldTransform) {
			model_->Draw(*b.worldTransform, camera_);
		}
	}

	for (const auto& e : enemies_) {
		if (e.isActive && e.worldTransform) {
			model_->Draw(*e.worldTransform, camera_);
		}
	}

	KamataEngine::Model::PostDraw();
}