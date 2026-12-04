#include "3d/WorldTransform.h"
#include "affine.h"
#include <KamataEngine.h>

using namespace KamataEngine;

void UpdateWorldTransform(WorldTransform& worldTransform) {
	// スケール、回転、平行移動を合成して行列を計算する
	worldTransform.matWorld_ = MakeAffineMatrix(worldTransform.scale_, worldTransform.rotation_, worldTransform.translation_);

	if (worldTransform.parent_ != nullptr) {
		worldTransform.matWorld_ = MatrixMultipry(worldTransform.matWorld_, worldTransform.parent_->matWorld_);
	}

	// 定数バッファに転送する
	worldTransform.TransferMatrix();
}