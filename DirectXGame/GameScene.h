#pragma once
#include "KamataEngine.h"
#include "SE.h"
#include <cstdint>
#include <memory>
#include <vector>

enum class SkillType {
	kNone,
	kSpread,
	kBeam,
};

enum class ViewMode {
	kDepth,      // 奥行き（奥から手前）
	kSideScroll, // 横スクロール（右から左）
};

enum class GamePhase {
	kNormal,    // 通常ウェーブ（雑魚敵）
	kBoss,      // ボスCAT戦フェーズ
	kSuperBoss, // 超強力ボス戦フェーズ（全種類の敵も出現）
};

enum class EnemyType {
	kNormal,    // 通常（直進）
	kWave,      // 波状移動（サインカーブで揺れる）
	kFast,      // 高速型（小さめ・速め）
	kEccentric, // 奇行種（enemy3：ワープ系）
	kTank,      // 集団型（enemy4：集団でくねくね移動）
};

struct Bullet3D {
	KamataEngine::Vector3 pos = {0.0f, 0.0f, 0.0f};
	KamataEngine::Vector3 vel = {0.0f, 0.0f, 2.0f};
	float radius = 1.2f;
	bool isActive = true;
	std::unique_ptr<KamataEngine::WorldTransform> worldTransform;
};

struct EnemyBullet3D {
	KamataEngine::Vector3 pos = {0.0f, 0.0f, 0.0f};
	KamataEngine::Vector3 vel = {0.0f, 0.0f, -0.6f};
	float radius = 1.1f;
	bool isActive = true;
	std::unique_ptr<KamataEngine::WorldTransform> worldTransform;
};

struct Enemy3D {
	KamataEngine::Vector3 pos = {0.0f, 0.0f, 40.0f};
	KamataEngine::Vector3 vel = {0.0f, 0.0f, -0.5f};
	EnemyType type = EnemyType::kNormal;
	int hp = 1;
	int moveTimer = 0;
	int actionTimer = 0;
	float baseX = 0.0f;
	float baseY = 0.0f;
	float scale = 1.4f;
	float radius = 2.0f;
	SkillType dropSkill = SkillType::kSpread;
	bool isActive = true;
	std::unique_ptr<KamataEngine::WorldTransform> worldTransform;
};

struct Boss3D {
	KamataEngine::Vector3 pos = {0.0f, 2.0f, 55.0f};
	KamataEngine::Vector3 homePos = {0.0f, 2.0f, 32.0f};
	int hp = 25;
	int maxHp = 25;
	int moveTimer = 0;
	int shotTimer = 0;
	float scale = 3.6f;
	float radius = 4.2f;
	bool isActive = false;
	std::unique_ptr<KamataEngine::WorldTransform> worldTransform;
};

struct PlayerPopup {
	int value = 0;
	int timer = 0;
	int maxTimer = 45;
	float offsetY = -36.0f;
	bool isExp = true; // true: 経験値, false: HP
};

class GameScene {
public:
	GameScene();
	~GameScene();

	void Initialize();
	void Update();
	void Draw();

	void SetDemoMode(bool isDemo) { isDemoMode_ = isDemo; }
	bool IsGameOver() const { return hp_ <= 0; }
	int GetScore() const { return score_; }

	void StopBgm() { StopAllBgm(); }

private:
	enum class BgmType {
		kNone,
		kNormal,    // sentou1.wav
		kBoss,      // sentouCAT.wav
		kSuperBoss, // sentou444.wav
	};

	void UpdateBgm();
	void StopAllBgm();

	void UpdateViewMode();
	void UpdatePlayer();
	void FireShot();
	void UpdateBullets();
	void SpawnEnemyByType(EnemyType type, float offsetIndex = 0.0f, float baseCenter = 0.0f);
	void UpdateEnemies();
	void StartBossPhase();
	void StartSuperBossPhase();
	void UpdateBoss();
	void FireBossShot(bool isSuper);
	void UpdateBossBullets();
	void CheckAbsorbAndCollisions();
	void ApplyTransform(KamataEngine::WorldTransform& wt, const KamataEngine::Vector3& pos, float scale);

	void GainExp(int amount);
	void DrawNumberAt(float centerX, float topY, int value, float digitW, float digitH);
	KamataEngine::Vector2 WorldToScreen(const KamataEngine::Vector3& worldPos);

private:
	static const int kScoreDigits_ = 6;
	uint32_t numberTexHandle_ = 0;
	KamataEngine::Sprite* scoreSprites_[kScoreDigits_] = {nullptr};

	uint32_t hpBgTexHandle_ = 0;
	uint32_t hpFillTexHandle_ = 0;
	uint32_t expBgTexHandle_ = 0;
	uint32_t expFillTexHandle_ = 0;

	KamataEngine::Sprite* hpBarBg_ = nullptr;
	KamataEngine::Sprite* hpBarFill_ = nullptr;
	KamataEngine::Sprite* expBarBg_ = nullptr;
	KamataEngine::Sprite* expBarFill_ = nullptr;
	KamataEngine::Sprite* bossHpBarBg_ = nullptr;
	KamataEngine::Sprite* bossHpBarFill_ = nullptr;

	static const int kPopupDigits_ = 4;
	KamataEngine::Sprite* popupSprites_[kPopupDigits_] = {nullptr};
	std::vector<PlayerPopup> popups_;

	KamataEngine::Sprite* bgSprite1_ = nullptr;
	KamataEngine::Sprite* bgSprite2_ = nullptr;
	uint32_t bgTexHandle_ = 0;
	float bgScrollX_ = 0.0f;
	const float kScreenWidth_ = 1280.0f;
	const float kScreenHeight_ = 720.0f;

	KamataEngine::Model* skydomeModel_ = nullptr;
	KamataEngine::WorldTransform skydomeTransform_;

	ViewMode viewMode_ = ViewMode::kDepth;
	GamePhase gamePhase_ = GamePhase::kNormal;
	int modeTimer_ = 0;
	const int kModeDuration_ = 600;

	// ボスCAT：10000スコアごとに20%の確率で出現
	const int kBossScoreStep_ = 5000;
	int nextBossRollScore_ = 5000;
	const int kBossSpawnChancePercent_ = 80;
	int bossCount_ = 0;

	// 超強力ボス：25000スコアごとに降臨（全種類の敵も同時出現）
	const int kSuperBossScoreStep_ = 10000;
	int nextSuperBossScore_ = 10000;
	bool isCurrentBossSuper_ = false;

	KamataEngine::Vector3 targetCameraPos_ = {0.0f, 2.0f, -25.0f};

	KamataEngine::Vector3 playerPos_ = {0.0f, 0.0f, 0.0f};
	float playerRadius_ = 2.0f;
	int hp_ = 3;
	int maxHp_ = 3;
	int exp_ = 0;
	int maxExp_ = 100;
	int level_ = 1;
	int score_ = 0;

	SkillType currentSkill_ = SkillType::kNone;
	int skillGauge_ = 0;

	std::vector<Bullet3D> bullets_;
	std::vector<Enemy3D> enemies_;
	std::vector<EnemyBullet3D> bossBullets_;
	Boss3D boss_;
	int spawnTimer_ = 0;
	int shotCooldown_ = 0;

	KamataEngine::Camera camera_;
	KamataEngine::WorldTransform worldTransform_;
	KamataEngine::Model* model_ = nullptr;
	KamataEngine::Model* playerBulletModel_ = nullptr;
	KamataEngine::Model* enemyBulletModel_ = nullptr;
	KamataEngine::Model* enemyModel_ = nullptr;
	KamataEngine::Model* enemy3Model_ = nullptr;
	KamataEngine::Model* enemy4Model_ = nullptr;
	KamataEngine::Model* bossModel_ = nullptr;

	bool isDemoMode_ = false;

	GameSeHandles seHandles_;

	// BGMハンドル・再生ハンドル管理
	uint32_t bgmNormalSoundHandle_ = 0;
	uint32_t bgmBossSoundHandle_ = 0;
	uint32_t bgmSuperBossSoundHandle_ = 0;

	uint32_t bgmNormalVoiceHandle_ = 0;
	uint32_t bgmBossVoiceHandle_ = 0;
	uint32_t bgmSuperBossVoiceHandle_ = 0;
	BgmType currentBgmType_ = BgmType::kNone;
};

void UpdateWorldTransform(KamataEngine::WorldTransform& worldTransform);