#pragma once
#include "audio/Audio.h"
#include <cstdint>

struct GameSeHandles {
	uint32_t enter = 0;    // audio/se/enter.wav（決定ボタン・決定キー）
	uint32_t damage = 0;   // audio/se/damege.wav（自機被弾）
	uint32_t warp = 0;     // audio/se/Inspiration.wav（enemy4ワープ）
	uint32_t enemyDie = 0; // audio/se/enemyDie.wav（敵死亡）
	uint32_t shot = 0;     // audio/se/shot.wav（弾発射）

	// 読み込み（Initialize 側で1回呼ぶ）
	void Load(KamataEngine::Audio* audio) {
		if (!audio) {
			return;
		}
		enter = audio->LoadWave("audio/se/enter.wav");
		damage = audio->LoadWave("audio/se/damege.wav");
		warp = audio->LoadWave("audio/se/Inspiration.wav");
		enemyDie = audio->LoadWave("audio/se/enemyDie.wav");
		shot = audio->LoadWave("audio/se/shot.wav");
	}
};