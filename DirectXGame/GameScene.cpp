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
	bossBullets_.clear();
	popups_.clear();

	delete model_;
	model_ = nullptr;
	delete bossModel_;
	bossModel_ = nullptr;
	delete skydomeModel_;
	skydomeModel_ = nullptr;
	delete bgSprite1_;
	bgSprite1_ = nullptr;
	delete bgSprite2_;
	bgSprite2_ = nullptr;
	delete enemyModel_;
	enemyModel_ = nullptr;
	delete playerBulletModel_;
	playerBulletModel_ = nullptr;
	delete enemyBulletModel_;
	enemyBulletModel_ = nullptr;
	delete enemy3Model_;
	enemy3Model_ = nullptr;
	delete enemy4Model_;
	enemy4Model_ = nullptr;

	for (int i = 0; i < kScoreDigits_; ++i) {
		delete scoreSprites_[i];
		scoreSprites_[i] = nullptr;
	}

	delete hpBarBg_;
	hpBarBg_ = nullptr;
	delete hpBarFill_;
	hpBarFill_ = nullptr;
	delete expBarBg_;
	expBarBg_ = nullptr;
	delete expBarFill_;
	expBarFill_ = nullptr;
	delete bossHpBarBg_;
	bossHpBarBg_ = nullptr;
	delete bossHpBarFill_;
	bossHpBarFill_ = nullptr;

	for (int i = 0; i < kPopupDigits_; ++i) {
		delete popupSprites_[i];
		popupSprites_[i] = nullptr;
	}
}

void GameScene::Initialize() {
	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	viewMode_ = ViewMode::kDepth;
	gamePhase_ = GamePhase::kNormal;
	modeTimer_ = 0;
	nextBossScore_ = kBossScoreStep_;
	bossCount_ = 0;
	targetCameraPos_ = {0.0f, 2.0f, -25.0f};

	playerPos_ = {0.0f, 0.0f, 0.0f};
	hp_ = 3;
	maxHp_ = 3;
	exp_ = 0;
	maxExp_ = 100;
	level_ = 1;
	score_ = 0;
	currentSkill_ = SkillType::kNone;
	skillGauge_ = 0;
	spawnTimer_ = 0;
	shotCooldown_ = 0;

	bullets_.clear();
	enemies_.clear();
	bossBullets_.clear();
	popups_.clear();
	boss_.isActive = false;

	camera_.Initialize();
	camera_.translation_ = targetCameraPos_;

	worldTransform_.Initialize();
	worldTransform_.rotation_ = {0.0f, 0.0f, 0.0f};

	delete model_;
	model_ = Model::CreateFromOBJ("cat");
	ApplyTransform(worldTransform_, playerPos_, 1.5f);

	// プレイヤー弾・敵弾のモデル読み込み（別OBJを使う場合はここを変更）
	delete playerBulletModel_;
	playerBulletModel_ = Model::CreateFromOBJ("Bullet");

	delete enemyBulletModel_;
	enemyBulletModel_ = Model::CreateFromOBJ("Bullet");

	delete bossModel_;
	bossModel_ = Model::CreateFromOBJ("BossCat");

	delete enemyModel_;
	enemyModel_ = Model::CreateFromOBJ("enemy2");

	delete enemy3Model_;
	enemy3Model_ = Model::CreateFromOBJ("enemy3");

	delete enemy4Model_;
	enemy4Model_ = Model::CreateFromOBJ("cube");

	bgTexHandle_ = TextureManager::Load("scroll_bg.png");
	bgSprite1_ = Sprite::Create(bgTexHandle_, {0.0f, 0.0f});
	bgSprite2_ = Sprite::Create(bgTexHandle_, {kScreenWidth_, 0.0f});
	bgSprite1_->SetSize({kScreenWidth_, kScreenHeight_});
	bgSprite2_->SetSize({kScreenWidth_, kScreenHeight_});
	bgScrollX_ = 0.0f;

	skydomeTransform_.Initialize();
	delete skydomeModel_;
	skydomeModel_ = Model::CreateFromOBJ("Skydome");
	skydomeTransform_.translation_ = {0.0f, 0.0f, 0.0f};
	skydomeTransform_.scale_ = {120.0f, 120.0f, 120.0f};
	UpdateWorldTransform(skydomeTransform_);

	numberTexHandle_ = TextureManager::Load("number.png");

	const float digitWidth = 32.0f;
	const float digitHeight = 48.0f;
	const float startX = 20.0f;
	const float startY = 20.0f;

	for (int i = 0; i < kScoreDigits_; ++i) {
		scoreSprites_[i] = Sprite::Create(numberTexHandle_, {startX + digitWidth * i, startY});
		scoreSprites_[i]->SetSize({digitWidth, digitHeight});
	}

	// スコア下にHPバー・経験値バー・ボスHPバーを配置
	hpBgTexHandle_ = TextureManager::Load("HP.png");
	hpFillTexHandle_ = TextureManager::Load("HPR.png");
	expBgTexHandle_ = TextureManager::Load("exp.png");
	expFillTexHandle_ = TextureManager::Load("expR.png");

	const float barWidth = 220.0f;
	const float barHeight = 16.0f;
	const float hpBarY = startY + digitHeight + 12.0f;
	const float expBarY = hpBarY + barHeight + 8.0f;
	const float bossBarY = expBarY + barHeight + 12.0f;

	hpBarBg_ = Sprite::Create(hpBgTexHandle_, {startX, hpBarY});
	hpBarBg_->SetSize({barWidth, barHeight});

	hpBarFill_ = Sprite::Create(hpFillTexHandle_, {startX, hpBarY});
	hpBarFill_->SetSize({barWidth, barHeight});

	expBarBg_ = Sprite::Create(expBgTexHandle_, {startX, expBarY});
	expBarBg_->SetSize({barWidth, barHeight});

	expBarFill_ = Sprite::Create(expFillTexHandle_, {startX, expBarY});
	expBarFill_->SetSize({0.0f, barHeight});

	bossHpBarBg_ = Sprite::Create(hpBgTexHandle_, {startX, bossBarY});
	bossHpBarBg_->SetSize({barWidth * 1.25f, barHeight + 4.0f});

	bossHpBarFill_ = Sprite::Create(hpFillTexHandle_, {startX, bossBarY});
	bossHpBarFill_->SetSize({barWidth * 1.25f, barHeight + 4.0f});

	for (int i = 0; i < kPopupDigits_; ++i) {
		popupSprites_[i] = Sprite::Create(numberTexHandle_, {0.0f, 0.0f});
		popupSprites_[i]->SetSize({20.0f, 30.0f});
	}
}

void GameScene::ApplyTransform(WorldTransform& wt, const Vector3& pos, float scale) {
	wt.translation_ = pos;
	wt.scale_ = {scale, scale, scale};
	UpdateWorldTransform(wt);
}

void GameScene::GainExp(int amount) {
	exp_ += amount;
	while (exp_ >= maxExp_) {
		exp_ -= maxExp_;
		level_++;
		maxExp_ += 50;
		hp_ = (std::min)(maxHp_, hp_ + 1);
	}
}

Vector2 GameScene::WorldToScreen(const Vector3& worldPos) {
	const Matrix4x4& view = camera_.matView;
	const Matrix4x4& proj = camera_.matProjection;

	float vx = worldPos.x * view.m[0][0] + worldPos.y * view.m[1][0] + worldPos.z * view.m[2][0] + view.m[3][0];
	float vy = worldPos.x * view.m[0][1] + worldPos.y * view.m[1][1] + worldPos.z * view.m[2][1] + view.m[3][1];
	float vz = worldPos.x * view.m[0][2] + worldPos.y * view.m[1][2] + worldPos.z * view.m[2][2] + view.m[3][2];
	float vw = worldPos.x * view.m[0][3] + worldPos.y * view.m[1][3] + worldPos.z * view.m[2][3] + view.m[3][3];

	float cx = vx * proj.m[0][0] + vy * proj.m[1][0] + vz * proj.m[2][0] + vw * proj.m[3][0];
	float cy = vx * proj.m[0][1] + vy * proj.m[1][1] + vz * proj.m[2][1] + vw * proj.m[3][1];
	float cw = vx * proj.m[0][3] + vy * proj.m[1][3] + vz * proj.m[2][3] + vw * proj.m[3][3];

	if (std::abs(cw) < 0.0001f) {
		return {-9999.0f, -9999.0f};
	}

	float ndcX = cx / cw;
	float ndcY = cy / cw;

	float screenX = (ndcX * 0.5f + 0.5f) * kScreenWidth_;
	float screenY = (-ndcY * 0.5f + 0.5f) * kScreenHeight_;
	return {screenX, screenY};
}

void GameScene::DrawNumberAt(float centerX, float topY, int value, float digitW, float digitH) {
	if (popupSprites_[0] == nullptr) {
		return;
	}

	const float texWidth = 320.0f;
	const float texHeight = 64.0f;
	const float cellW = texWidth / 10.0f;
	const float cellH = texHeight;

	int absVal = std::abs(value);
	int digits[kPopupDigits_] = {0};
	int temp = absVal;
	for (int i = kPopupDigits_ - 1; i >= 0; --i) {
		digits[i] = temp % 10;
		temp /= 10;
	}

	int startIdx = kPopupDigits_ - 1;
	for (int i = 0; i < kPopupDigits_ - 1; ++i) {
		if (digits[i] != 0) {
			startIdx = i;
			break;
		}
	}

	int count = kPopupDigits_ - startIdx;
	float totalW = digitW * static_cast<float>(count);
	float leftX = centerX - totalW * 0.5f;

	for (int i = startIdx; i < kPopupDigits_; ++i) {
		int drawIdx = i - startIdx;
		float left = cellW * static_cast<float>(digits[i]);
		popupSprites_[drawIdx]->SetPosition({leftX + digitW * static_cast<float>(drawIdx), topY});
		popupSprites_[drawIdx]->SetSize({digitW, digitH});
		popupSprites_[drawIdx]->SetTextureRect({left, 0.0f}, {cellW, cellH});
		popupSprites_[drawIdx]->Draw();
	}
}

void GameScene::UpdateViewMode() {
	modeTimer_++;
	if (modeTimer_ >= kModeDuration_) {
		modeTimer_ = 0;
		if (viewMode_ == ViewMode::kDepth) {
			viewMode_ = ViewMode::kSideScroll;
			targetCameraPos_ = {0.0f, 0.0f, -28.0f};
			playerPos_.x = -12.0f;
			playerPos_.z = 0.0f;
			if (boss_.isActive) {
				boss_.homePos = {11.0f, 0.0f, 0.0f};
			}
		} else {
			viewMode_ = ViewMode::kDepth;
			targetCameraPos_ = {0.0f, 2.0f, -25.0f};
			playerPos_.x = 0.0f;
			playerPos_.z = 0.0f;
			if (boss_.isActive) {
				boss_.homePos = {0.0f, 2.0f, 32.0f};
			}
		}
	}

	camera_.translation_.x += (targetCameraPos_.x - camera_.translation_.x) * 0.08f;
	camera_.translation_.y += (targetCameraPos_.y - camera_.translation_.y) * 0.08f;
	camera_.translation_.z += (targetCameraPos_.z - camera_.translation_.z) * 0.08f;
}

void GameScene::StartBossPhase() {
	gamePhase_ = GamePhase::kBoss;
	bossCount_++;
	nextBossScore_ += kBossScoreStep_;

	enemies_.clear();
	bossBullets_.clear();

	boss_.isActive = true;
	boss_.maxHp = 25 + (bossCount_ - 1) * 10;
	boss_.hp = boss_.maxHp;
	boss_.moveTimer = 0;
	boss_.shotTimer = 30;
	boss_.scale = 3.6f;
	boss_.radius = 4.2f;

	if (viewMode_ == ViewMode::kDepth) {
		boss_.homePos = {0.0f, 2.0f, 32.0f};
		boss_.pos = {0.0f, 2.0f, 65.0f};
	} else {
		boss_.homePos = {11.0f, 0.0f, 0.0f};
		boss_.pos = {28.0f, 0.0f, 0.0f};
	}

	boss_.worldTransform = std::make_unique<WorldTransform>();
	boss_.worldTransform->Initialize();
	ApplyTransform(*boss_.worldTransform, boss_.pos, boss_.scale);
}

void GameScene::UpdateBoss() {
	if (!boss_.isActive || !boss_.worldTransform) {
		return;
	}

	boss_.moveTimer++;

	float swayX = std::sin(static_cast<float>(boss_.moveTimer) * 0.035f) * 8.5f;
	float swayY = std::cos(static_cast<float>(boss_.moveTimer) * 0.05f) * 3.5f;

	Vector3 desiredPos = boss_.homePos;
	if (viewMode_ == ViewMode::kDepth) {
		desiredPos.x += swayX;
		desiredPos.y += swayY;
	} else {
		desiredPos.y += swayY * 1.4f;
		desiredPos.x += std::sin(static_cast<float>(boss_.moveTimer) * 0.03f) * 2.0f;
	}

	boss_.pos.x += (desiredPos.x - boss_.pos.x) * 0.06f;
	boss_.pos.y += (desiredPos.y - boss_.pos.y) * 0.06f;
	boss_.pos.z += (desiredPos.z - boss_.pos.z) * 0.06f;

	int shotInterval = (boss_.hp <= boss_.maxHp / 2) ? 42 : 65;
	boss_.shotTimer++;
	if (boss_.shotTimer >= shotInterval) {
		boss_.shotTimer = 0;
		FireBossShot();
	}

	boss_.worldTransform->rotation_.y += 0.025f;
	boss_.worldTransform->rotation_.x += 0.01f;
	ApplyTransform(*boss_.worldTransform, boss_.pos, boss_.scale);
}

void GameScene::FireBossShot() {
	float dx = playerPos_.x - boss_.pos.x;
	float dy = playerPos_.y - boss_.pos.y;
	float dz = playerPos_.z - boss_.pos.z;
	float len = std::sqrt(dx * dx + dy * dy + dz * dz);
	if (len < 0.001f) {
		return;
	}

	float speed = (viewMode_ == ViewMode::kDepth) ? 0.85f : 0.65f;
	Vector3 baseDir = {dx / len, dy / len, dz / len};

	float angles[3] = {-0.18f, 0.0f, 0.18f};
	for (float ang : angles) {
		EnemyBullet3D eb;
		eb.pos = boss_.pos;
		eb.radius = 1.1f;
		eb.isActive = true;

		float cosA = std::cos(ang);
		float sinA = std::sin(ang);
		if (viewMode_ == ViewMode::kDepth) {
			float vx = baseDir.x * cosA - baseDir.z * sinA;
			float vz = baseDir.x * sinA + baseDir.z * cosA;
			eb.vel = {vx * speed, baseDir.y * speed, vz * speed};
		} else {
			float vx = baseDir.x * cosA - baseDir.y * sinA;
			float vy = baseDir.x * sinA + baseDir.y * cosA;
			eb.vel = {vx * speed, vy * speed, 0.0f};
		}

		eb.worldTransform = std::make_unique<WorldTransform>();
		eb.worldTransform->Initialize();
		ApplyTransform(*eb.worldTransform, eb.pos, 0.8f);
		bossBullets_.push_back(std::move(eb));
	}
}

void GameScene::UpdateBossBullets() {
	for (auto& eb : bossBullets_) {
		if (!eb.isActive || !eb.worldTransform) {
			continue;
		}

		eb.pos.x += eb.vel.x;
		eb.pos.y += eb.vel.y;
		eb.pos.z += eb.vel.z;

		if (eb.pos.z > 85.0f || eb.pos.z < -45.0f || std::abs(eb.pos.x) > 32.0f || std::abs(eb.pos.y) > 26.0f) {
			eb.isActive = false;
			continue;
		}

		eb.worldTransform->rotation_.z -= 0.15f;
		ApplyTransform(*eb.worldTransform, eb.pos, 0.8f);
	}
}

void GameScene::Update() {
	if (gamePhase_ == GamePhase::kNormal && score_ >= nextBossScore_) {
		StartBossPhase();
	}

	UpdateViewMode();
	UpdatePlayer();
	UpdateBullets();

	if (gamePhase_ == GamePhase::kNormal) {
		UpdateEnemies();
	} else {
		UpdateBoss();
		UpdateBossBullets();
	}

	CheckAbsorbAndCollisions();

	bullets_.erase(std::remove_if(bullets_.begin(), bullets_.end(), [](const Bullet3D& b) { return !b.isActive; }), bullets_.end());
	enemies_.erase(std::remove_if(enemies_.begin(), enemies_.end(), [](const Enemy3D& e) { return !e.isActive; }), enemies_.end());
	bossBullets_.erase(std::remove_if(bossBullets_.begin(), bossBullets_.end(), [](const EnemyBullet3D& eb) { return !eb.isActive; }), bossBullets_.end());

	for (auto& p : popups_) {
		p.timer++;
		p.offsetY -= 0.75f;
	}
	popups_.erase(std::remove_if(popups_.begin(), popups_.end(), [](const PlayerPopup& p) { return p.timer >= p.maxTimer; }), popups_.end());

	if (currentSkill_ != SkillType::kNone) {
		skillGauge_--;
		if (skillGauge_ <= 0) {
			currentSkill_ = SkillType::kNone;
			skillGauge_ = 0;
		}
	}

	if (viewMode_ == ViewMode::kDepth) {
		skydomeTransform_.rotation_.y += 0.0015f;
		UpdateWorldTransform(skydomeTransform_);
	}

	// 横スクロール時はモデルを右向き（Y軸回転）にし、奥行き時は正面（0）に固定
	if (viewMode_ == ViewMode::kSideScroll) {
		worldTransform_.rotation_ = {0.0f, 1.5708f, 0.0f}; // 約 +90度（逆向きなら -1.5708f）
	} else {
		worldTransform_.rotation_ = {0.0f, 0.0f, 0.0f};
	}
	ApplyTransform(worldTransform_, playerPos_, 1.5f);

	camera_.UpdateMatrix();
}

void GameScene::UpdatePlayer() {
	// デモモード：勝手に動いて弾を撃つ
	if (isDemoMode_) {
		float t = static_cast<float>(modeTimer_) * 0.04f;
		if (viewMode_ == ViewMode::kDepth) {
			playerPos_.x = std::sin(t) * 8.0f;
			playerPos_.y = std::cos(t * 1.3f) * 4.5f;
		} else {
			playerPos_.x = -11.0f + std::cos(t * 0.8f) * 2.5f;
			playerPos_.y = std::sin(t * 1.2f) * 6.0f;
		}
		playerPos_.z += (0.0f - playerPos_.z) * 0.2f;

		if (shotCooldown_ > 0) {
			shotCooldown_--;
		}
		if (shotCooldown_ <= 0) {
			FireShot();
		}
		return;
	}

	Input* input = Input::GetInstance();

	float moveSpeedX = (viewMode_ == ViewMode::kDepth) ? 0.30f : 0.32f;
	float moveSpeedY = (viewMode_ == ViewMode::kDepth) ? 0.28f : 0.32f;

	if (input->PushKey(DIK_A) || input->PushKey(DIK_LEFT)) {
		playerPos_.x -= moveSpeedX;
	}
	if (input->PushKey(DIK_D) || input->PushKey(DIK_RIGHT)) {
		playerPos_.x += moveSpeedX;
	}
	if (input->PushKey(DIK_W) || input->PushKey(DIK_UP)) {
		playerPos_.y += moveSpeedY;
	}
	if (input->PushKey(DIK_S) || input->PushKey(DIK_DOWN)) {
		playerPos_.y -= moveSpeedY;
	}

	playerPos_.z += (0.0f - playerPos_.z) * 0.2f;

	const float limitX = 16.5f;
	const float limitY = 10.5f;
	if (playerPos_.x > limitX) {
		playerPos_.x = limitX;
	}
	if (playerPos_.x < -limitX) {
		playerPos_.x = -limitX;
	}
	if (playerPos_.y > limitY) {
		playerPos_.y = limitY;
	}
	if (playerPos_.y < -limitY) {
		playerPos_.y = -limitY;
	}

	if (shotCooldown_ > 0) {
		shotCooldown_--;
	}

	if ((input->PushKey(DIK_Z) || input->PushKey(DIK_SPACE)) && shotCooldown_ <= 0) {
		FireShot();
	}

	// デバッグ用：Hキーを押した瞬間に最大HPと現在HPを1増やす
	static bool prevDebugHpKey = false;
	bool isDebugHpKey = input->PushKey(DIK_H);
	if (isDebugHpKey && !prevDebugHpKey) {
		maxHp_ += 1;
		hp_ = (std::min)(maxHp_, hp_ + 1);
	}
	prevDebugHpKey = isDebugHpKey;


}

void GameScene::FireShot() {
	shotCooldown_ = 10;

	auto addBullet = [&](const Vector3& pos, const Vector3& vel, float radius, float scale) {
		Bullet3D b;
		b.pos = pos;
		b.vel = vel;
		b.radius = radius;
		b.isActive = true;
		b.worldTransform = std::make_unique<WorldTransform>();
		b.worldTransform->Initialize();
		ApplyTransform(*b.worldTransform, b.pos, scale);
		bullets_.push_back(std::move(b));
	};

	if (viewMode_ == ViewMode::kDepth) {
		Vector3 muzzle = {playerPos_.x, playerPos_.y, playerPos_.z + 2.0f};
		switch (currentSkill_) {
		case SkillType::kNone:
			addBullet(muzzle, {0.0f, 0.0f, 2.2f}, 1.2f, 0.6f);
			break;
		case SkillType::kSpread:
			addBullet(muzzle, {-0.35f, 0.0f, 2.1f}, 1.2f, 0.6f);
			addBullet(muzzle, {0.0f, 0.0f, 2.2f}, 1.2f, 0.6f);
			addBullet(muzzle, {0.35f, 0.0f, 2.1f}, 1.2f, 0.6f);
			break;
		case SkillType::kBeam:
			addBullet(muzzle, {0.0f, 0.0f, 3.0f}, 2.2f, 1.2f);
			break;
		}
	} else {
		Vector3 muzzle = {playerPos_.x + 2.0f, playerPos_.y, playerPos_.z};
		switch (currentSkill_) {
		case SkillType::kNone:
			addBullet(muzzle, {1.8f, 0.0f, 0.0f}, 1.2f, 0.6f);
			break;
		case SkillType::kSpread:
			addBullet(muzzle, {1.7f, 0.35f, 0.0f}, 1.2f, 0.6f);
			addBullet(muzzle, {1.8f, 0.0f, 0.0f}, 1.2f, 0.6f);
			addBullet(muzzle, {1.7f, -0.35f, 0.0f}, 1.2f, 0.6f);
			break;
		case SkillType::kBeam:
			addBullet(muzzle, {2.6f, 0.0f, 0.0f}, 2.2f, 1.2f);
			break;
		}
	}
}

void GameScene::UpdateBullets() {
	for (auto& b : bullets_) {
		if (!b.isActive || !b.worldTransform)
			continue;

		b.pos.x += b.vel.x;
		b.pos.y += b.vel.y;
		b.pos.z += b.vel.z;

		if (b.pos.z > 80.0f || b.pos.z < -40.0f || std::abs(b.pos.x) > 30.0f || std::abs(b.pos.y) > 25.0f) {
			b.isActive = false;
			continue;
		}

		b.worldTransform->rotation_.z += 0.2f;
		float scale = (b.radius >= 2.0f) ? 1.2f : 0.6f;
		ApplyTransform(*b.worldTransform, b.pos, scale);
	}
}

void GameScene::UpdateEnemies() {
	if (viewMode_ == ViewMode::kSideScroll) {
		bgScrollX_ -= 4.0f;
		if (bgScrollX_ <= -kScreenWidth_) {
			bgScrollX_ += kScreenWidth_;
		}
	}
	bgSprite1_->SetPosition({bgScrollX_, 0.0f});
	bgSprite2_->SetPosition({bgScrollX_ + kScreenWidth_, 0.0f});

	Input* input = Input::GetInstance();
	bool isAbsorbing = !isDemoMode_ && (input->PushKey(DIK_X) || input->PushKey(DIK_LSHIFT));

	spawnTimer_++;
	if (spawnTimer_ >= 45) {
		spawnTimer_ = 0;

		int typeRoll = std::rand() % 5;

		// enemy4：3体集団でくねくねしながら迫る
		if (typeRoll == 4) {
			const int groupCount = 3;
			float baseCenter = (viewMode_ == ViewMode::kDepth) ? (-10.0f + static_cast<float>(std::rand() % 21)) : (-5.0f + static_cast<float>(std::rand() % 11));

			for (int i = 0; i < groupCount; ++i) {
				Enemy3D e;
				e.isActive = true;
				e.type = EnemyType::kTank;
				e.hp = 1;
				e.moveTimer = i * 10;
				e.actionTimer = 0;
				e.scale = 1.35f;
				e.radius = 1.9f;
				e.dropSkill = ((std::rand() % 2) == 0) ? SkillType::kSpread : SkillType::kBeam;

				if (viewMode_ == ViewMode::kDepth) {
					float xOffset = std::clamp(baseCenter + static_cast<float>(i - 1) * 3.2f, -15.0f, 15.0f);
					float yOffset = -3.0f + static_cast<float>(i - 1) * 2.0f;
					e.pos = {xOffset, yOffset, 50.0f + static_cast<float>(i) * 3.5f};
					e.baseX = xOffset;
					e.baseY = yOffset;
					e.vel = {0.0f, 0.0f, -0.55f};
				} else {
					float yOffset = std::clamp(baseCenter + static_cast<float>(i - 1) * 3.0f, -8.0f, 8.0f);
					e.pos = {18.0f + static_cast<float>(i) * 3.5f, yOffset, 0.0f};
					e.baseX = 18.0f;
					e.baseY = yOffset;
					e.vel = {-0.34f, 0.0f, 0.0f};
				}

				e.worldTransform = std::make_unique<WorldTransform>();
				e.worldTransform->Initialize();
				ApplyTransform(*e.worldTransform, e.pos, e.scale);
				enemies_.push_back(std::move(e));
			}
		} else {
			Enemy3D e;
			e.isActive = true;
			e.hp = 1;
			e.moveTimer = 0;
			e.actionTimer = 0;
			e.dropSkill = ((std::rand() % 2) == 0) ? SkillType::kSpread : SkillType::kBeam;

			if (typeRoll == 0) {
				e.type = EnemyType::kNormal;
				e.scale = 1.4f;
				e.radius = 2.0f;
			} else if (typeRoll == 1) {
				e.type = EnemyType::kWave;
				e.scale = 1.3f;
				e.radius = 1.9f;
			} else if (typeRoll == 2) {
				e.type = EnemyType::kFast;
				e.scale = 1.0f;
				e.radius = 1.5f;
			} else {
				// enemy3：ワープ系奇行種
				e.type = EnemyType::kEccentric;
				e.scale = 1.35f;
				e.radius = 1.9f;
			}

			if (viewMode_ == ViewMode::kDepth) {
				float xOffset = -14.0f + static_cast<float>(std::rand() % 29);
				float yOffset = -8.0f + static_cast<float>(std::rand() % 17);
				float speedZ = (e.type == EnemyType::kFast) ? -0.85f : (e.type == EnemyType::kEccentric ? -0.45f : -0.5f);
				e.pos = {xOffset, yOffset, 50.0f};
				e.baseX = xOffset;
				e.baseY = yOffset;
				e.vel = {0.0f, 0.0f, speedZ};
			} else {
				float yOffset = -8.5f + static_cast<float>(std::rand() % 18);
				float speedX = (e.type == EnemyType::kFast) ? -0.52f : (e.type == EnemyType::kEccentric ? -0.26f : -0.28f);
				e.pos = {18.0f, yOffset, 0.0f};
				e.baseX = 18.0f;
				e.baseY = yOffset;
				e.vel = {speedX, 0.0f, 0.0f};
			}

			e.worldTransform = std::make_unique<WorldTransform>();
			e.worldTransform->Initialize();
			ApplyTransform(*e.worldTransform, e.pos, e.scale);
			enemies_.push_back(std::move(e));
		}
	}

	for (auto& e : enemies_) {
		if (!e.isActive || !e.worldTransform)
			continue;

		e.moveTimer++;

		float dx = playerPos_.x - e.pos.x;
		float dy = playerPos_.y - e.pos.y;
		float dz = playerPos_.z - e.pos.z;
		float distSq = dx * dx + dy * dy + dz * dz;
		float pullRange = 22.0f;

		if (isAbsorbing && distSq <= pullRange * pullRange && distSq > 0.001f) {
			float dist = std::sqrt(distSq);
			float pullSpeed = 0.85f;
			e.pos.x += (dx / dist) * pullSpeed;
			e.pos.y += (dy / dist) * pullSpeed;
			e.pos.z += (dz / dist) * pullSpeed;
		} else {
			e.pos.x += e.vel.x;
			e.pos.y += e.vel.y;
			e.pos.z += e.vel.z;

			if (e.type == EnemyType::kWave) {
				float waveOffset = std::sin(static_cast<float>(e.moveTimer) * 0.08f) * 3.5f;
				if (viewMode_ == ViewMode::kDepth) {
					e.pos.x += std::cos(static_cast<float>(e.moveTimer) * 0.08f) * 0.25f;
					e.pos.y = e.baseY + waveOffset * 0.5f;
				} else {
					e.pos.y = e.baseY + waveOffset;
				}
			} else if (e.type == EnemyType::kEccentric) {
				// enemy3：一定間隔でワープ
				e.actionTimer++;
				if (e.actionTimer >= 40) {
					e.actionTimer = 0;
					if (viewMode_ == ViewMode::kDepth) {
						float warpX = -14.0f + static_cast<float>(std::rand() % 29);
						float warpY = -8.0f + static_cast<float>(std::rand() % 17);
						float warpZ = std::clamp(e.pos.z - (4.0f + static_cast<float>(std::rand() % 8)), -5.0f, 50.0f);
						e.pos = {warpX, warpY, warpZ};
					} else {
						float warpX = std::clamp(e.pos.x - (3.0f + static_cast<float>(std::rand() % 7)), -14.0f, 18.0f);
						float warpY = -8.0f + static_cast<float>(std::rand() % 18);
						e.pos = {warpX, warpY, 0.0f};
					}
				}
			} else if (e.type == EnemyType::kTank) {
				// enemy4：集団でくねくねしながら迫る
				float t = static_cast<float>(e.moveTimer) * 0.12f;
				if (viewMode_ == ViewMode::kDepth) {
					e.pos.x += std::sin(t) * 0.45f;
					e.pos.y += std::cos(t * 0.7f) * 0.25f;
					e.pos.x = std::clamp(e.pos.x, -16.0f, 16.0f);
					e.pos.y = std::clamp(e.pos.y, -9.5f, 9.5f);
				} else {
					e.pos.y += std::sin(t) * 0.45f;
					e.pos.y = std::clamp(e.pos.y, -9.5f, 9.5f);
				}
			}
		}

		if (e.pos.z < -12.0f || e.pos.x < -22.0f) {
			e.isActive = false;
			continue;
		}

		if (e.type == EnemyType::kEccentric) {
			e.worldTransform->rotation_.x += 0.16f;
			e.worldTransform->rotation_.y -= 0.20f;
			e.worldTransform->rotation_.z += 0.12f;
		} else {
			e.worldTransform->rotation_.y -= (e.type == EnemyType::kFast) ? 0.12f : 0.04f;
		}
		ApplyTransform(*e.worldTransform, e.pos, e.scale);
	}
}

void GameScene::CheckAbsorbAndCollisions() {
	for (auto& b : bullets_) {
		if (!b.isActive)
			continue;
		for (auto& e : enemies_) {
			if (!e.isActive)
				continue;

			float dx = b.pos.x - e.pos.x;
			float dy = b.pos.y - e.pos.y;
			float dz = b.pos.z - e.pos.z;
			float rSum = b.radius + e.radius;
			if (dx * dx + dy * dy + dz * dz <= rSum * rSum) {
				b.isActive = false;
				e.hp--;
				if (e.hp <= 0) {
					e.isActive = false;
					int gainedExp = (e.type == EnemyType::kFast) ? 35 : (e.type == EnemyType::kTank ? 30 : 25);
					score_ += (e.type == EnemyType::kFast) ? 150 : (e.type == EnemyType::kTank ? 120 : 100);
					GainExp(gainedExp);
				}
				break;
			}
		}
	}

	if (boss_.isActive) {
		for (auto& b : bullets_) {
			if (!b.isActive) {
				continue;
			}
			float dx = b.pos.x - boss_.pos.x;
			float dy = b.pos.y - boss_.pos.y;
			float dz = b.pos.z - boss_.pos.z;
			float rSum = b.radius + boss_.radius;
			if (dx * dx + dy * dy + dz * dz <= rSum * rSum) {
				b.isActive = false;
				boss_.hp--;
				score_ += 50;

				if (boss_.hp <= 0) {
					boss_.hp = 0;
					boss_.isActive = false;
					bossBullets_.clear();
					gamePhase_ = GamePhase::kNormal;
					score_ += 500;
					GainExp(80);
					popups_.push_back({80, 0, 60, -45.0f, true});

					while (nextBossScore_ <= score_) {
						nextBossScore_ += kBossScoreStep_;
					}
				}
			}
		}
	}

	bool isAbsorbing = !isDemoMode_ && (Input::GetInstance()->PushKey(DIK_X) || Input::GetInstance()->PushKey(DIK_LSHIFT));

	for (auto& e : enemies_) {
		if (!e.isActive)
			continue;

		float dx = playerPos_.x - e.pos.x;
		float dy = playerPos_.y - e.pos.y;
		float dz = playerPos_.z - e.pos.z;
		float rSum = playerRadius_ + e.radius + (isAbsorbing ? 2.5f : 0.0f);

		if (dx * dx + dy * dy + dz * dz <= rSum * rSum) {
			e.isActive = false;
			if (isAbsorbing) {
				currentSkill_ = e.dropSkill;
				skillGauge_ = 300;
				score_ += 50;
				GainExp(20);
				popups_.push_back({20, 0, 45, -36.0f, true});
			} else if (!isDemoMode_) {
				hp_ = (std::max)(0, hp_ - 1);
				popups_.push_back({hp_, 0, 50, -42.0f, false});
			}
		}
	}

	for (auto& eb : bossBullets_) {
		if (!eb.isActive) {
			continue;
		}
		float dx = playerPos_.x - eb.pos.x;
		float dy = playerPos_.y - eb.pos.y;
		float dz = playerPos_.z - eb.pos.z;
		float rSum = playerRadius_ + eb.radius + (isAbsorbing ? 2.0f : 0.0f);
		if (dx * dx + dy * dy + dz * dz <= rSum * rSum) {
			eb.isActive = false;
			if (isAbsorbing) {
				GainExp(10);
				score_ += 20;
				popups_.push_back({10, 0, 40, -34.0f, true});
			} else if (!isDemoMode_) {
				hp_ = (std::max)(0, hp_ - 1);
				popups_.push_back({hp_, 0, 50, -42.0f, false});
			}
		}
	}

	if (boss_.isActive && !isDemoMode_) {
		float dx = playerPos_.x - boss_.pos.x;
		float dy = playerPos_.y - boss_.pos.y;
		float dz = playerPos_.z - boss_.pos.z;
		float rSum = playerRadius_ + boss_.radius;
		if (dx * dx + dy * dy + dz * dz <= rSum * rSum) {
			hp_ = (std::max)(0, hp_ - 1);
			popups_.push_back({hp_, 0, 50, -42.0f, false});
		}
	}
}

void GameScene::Draw() {
	if (model_ == nullptr) {
		return;
	}

	if (viewMode_ == ViewMode::kSideScroll && bgSprite1_ && bgSprite2_) {
		Sprite::PreDraw(nullptr, Sprite::BlendMode::kNormal);
		bgSprite1_->Draw();
		bgSprite2_->Draw();
		Sprite::PostDraw();
	}

	KamataEngine::Model::PreDraw();

	if (viewMode_ == ViewMode::kDepth && skydomeModel_ != nullptr) {
		skydomeModel_->Draw(skydomeTransform_, camera_);
	}

	// 自機
	model_->Draw(worldTransform_, camera_);

	// プレイヤー弾
	Model* drawPlayerBulletModel = (playerBulletModel_ != nullptr) ? playerBulletModel_ : model_;
	for (const auto& b : bullets_) {
		if (b.isActive && b.worldTransform) {
			drawPlayerBulletModel->Draw(*b.worldTransform, camera_);
		}
	}

	// 雑魚敵（種別ごとにモデル切り替え）
	for (const auto& e : enemies_) {
		if (e.isActive && e.worldTransform) {
			Model* targetModel = enemyModel_;
			if (e.type == EnemyType::kEccentric && enemy3Model_ != nullptr) {
				targetModel = enemy3Model_;
			} else if (e.type == EnemyType::kTank && enemy4Model_ != nullptr) {
				targetModel = enemy4Model_;
			}
			if (targetModel == nullptr) {
				targetModel = model_;
			}
			targetModel->Draw(*e.worldTransform, camera_);
		}
	}

	// ボス
	if (boss_.isActive && boss_.worldTransform) {
		Model* drawBossModel = (bossModel_ != nullptr) ? bossModel_ : model_;
		drawBossModel->Draw(*boss_.worldTransform, camera_);
	}

	// 敵弾
	Model* drawEnemyBulletModel = (enemyBulletModel_ != nullptr) ? enemyBulletModel_ : model_;
	for (const auto& eb : bossBullets_) {
		if (eb.isActive && eb.worldTransform) {
			drawEnemyBulletModel->Draw(*eb.worldTransform, camera_);
		}
	}

	KamataEngine::Model::PostDraw();

	const float barWidth = 220.0f;
	const float barHeight = 16.0f;

	float hpRate = (maxHp_ > 0) ? static_cast<float>(hp_) / static_cast<float>(maxHp_) : 0.0f;
	hpRate = std::clamp(hpRate, 0.0f, 1.0f);
	if (hpBarFill_ != nullptr) {
		hpBarFill_->SetSize({barWidth * hpRate, barHeight});
	}

	float expRate = (maxExp_ > 0) ? static_cast<float>(exp_) / static_cast<float>(maxExp_) : 0.0f;
	expRate = std::clamp(expRate, 0.0f, 1.0f);
	if (expBarFill_ != nullptr) {
		expBarFill_->SetSize({barWidth * expRate, barHeight});
	}

	float bossHpRate = 0.0f;
	if (boss_.isActive && boss_.maxHp > 0) {
		bossHpRate = static_cast<float>(boss_.hp) / static_cast<float>(boss_.maxHp);
		bossHpRate = std::clamp(bossHpRate, 0.0f, 1.0f);
		if (bossHpBarFill_ != nullptr) {
			bossHpBarFill_->SetSize({barWidth * 1.25f * bossHpRate, barHeight + 4.0f});
		}
	}

	// デモモード中は左上のスコア・HP/EXPバー・ポップアップを描画しない
	if (!isDemoMode_) {
		Sprite::PreDraw(nullptr, Sprite::BlendMode::kNormal);

		if (scoreSprites_[0] != nullptr) {
			const float texWidth = 320.0f;
			const float texHeight = 64.0f;
			const float cellW = texWidth / 10.0f;
			const float cellH = texHeight;

			int displayScore = (std::max)(0, score_);
			int maxVal = 1;
			for (int i = 0; i < kScoreDigits_; ++i) {
				maxVal *= 10;
			}
			if (displayScore >= maxVal) {
				displayScore = maxVal - 1;
			}

			int temp = displayScore;
			int digits[kScoreDigits_] = {0};
			for (int i = kScoreDigits_ - 1; i >= 0; --i) {
				digits[i] = temp % 10;
				temp /= 10;
			}

			for (int i = 0; i < kScoreDigits_; ++i) {
				float left = cellW * static_cast<float>(digits[i]);
				scoreSprites_[i]->SetTextureRect({left, 0.0f}, {cellW, cellH});
				scoreSprites_[i]->Draw();
			}
		}

		if (hpBarBg_ != nullptr) {
			hpBarBg_->Draw();
		}
		if (hpBarFill_ != nullptr && hpRate > 0.0f) {
			hpBarFill_->Draw();
		}
		if (expBarBg_ != nullptr) {
			expBarBg_->Draw();
		}
		if (expBarFill_ != nullptr && expRate > 0.0f) {
			expBarFill_->Draw();
		}

		if (boss_.isActive) {
			if (bossHpBarBg_ != nullptr) {
				bossHpBarBg_->Draw();
			}
			if (bossHpBarFill_ != nullptr && bossHpRate > 0.0f) {
				bossHpBarFill_->Draw();
			}
		}

		if (!popups_.empty()) {
			Vector2 playerScreen = WorldToScreen({playerPos_.x, playerPos_.y + 1.5f, playerPos_.z});
			for (const auto& p : popups_) {
				DrawNumberAt(playerScreen.x, playerScreen.y + p.offsetY, p.value, 20.0f, 30.0f);
			}
		}

		Sprite::PostDraw();
	}
}