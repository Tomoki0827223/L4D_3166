#pragma once
#include "KamataEngine.h"
#include <memory>
#include <vector>

// 吸収できる能力の種類（必要に応じて増やしていく）
enum class SkillType {
	kNone,   // 通常ショットのみ
	kSpread, // 拡散ショット例
	kBeam,   // 高威力・貫通系の例
};

struct Bullet {
	float x = 0.0f;
	float y = 0.0f;
	float vx = 0.0f;
	float vy = 0.0f;
	float radius = 8.0f;
	bool isActive = true;
	std::unique_ptr<KamataEngine::WorldTransform> worldTransform;
};

struct Enemy {
	float x = 0.0f;
	float y = 0.0f;
	float vx = -3.0f;
	float radius = 20.0f;
	SkillType dropSkill = SkillType::kSpread; // 吸収したときに得られる能力
	bool isActive = true;
	std::unique_ptr<KamataEngine::WorldTransform> worldTransform;
};

class GameScene {
public:
	GameScene();
	~GameScene();

	void Initialize();
	void Update();
	void Draw();

private:
	void UpdatePlayer();
	void FireShot();
	void UpdateBullets();
	void UpdateEnemies();
	void CheckAbsorbAndCollisions();
	void SyncWorldTransform(KamataEngine::WorldTransform& wt, float x, float y, float scale = 1.0f);

private:
	// 自機パラメータ
	float playerX_ = 200.0f;
	float playerY_ = 360.0f;
	float playerSpeed_ = 6.0f;
	float playerRadius_ = 20.0f;
	int hp_ = 3;
	int score_ = 0;

	// 現在の吸収能力
	SkillType currentSkill_ = SkillType::kNone;
	int skillGauge_ = 0; // 能力の残り時間やゲージ用

	// エンティティ管理
	std::vector<Bullet> bullets_;
	std::vector<Enemy> enemies_;
	int spawnTimer_ = 0;
	int shotCooldown_ = 0;

	KamataEngine::Camera camera_;
	KamataEngine::WorldTransform worldTransform_;
	KamataEngine::Model* model_ = nullptr; // 自機・弾・敵すべて共通のcubeモデル
};

// クラス外の独立関数として宣言
void UpdateWorldTransform(KamataEngine::WorldTransform& worldTransform);