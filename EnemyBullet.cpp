#include "EnemyBullet.h"

EnemyBullet::EnemyBullet() {
	pos.x = -100.0f;
	pos.y = -100.0f;
	radius = 8.0f;
	speed = 8.0f;
	isShot = false;
}

void EnemyBullet::Shot(Vector2 enemyPos) {
	pos = enemyPos;
	isShot = true;
}

void EnemyBullet::Update() {
	if (isShot) {
		pos.y += speed;
		if (pos.y >= 720.0f) {
			isShot = false;
		}
	}
}

void EnemyBullet::Draw() {
	if (isShot) {
		Novice::DrawEllipse(
			static_cast<int>(pos.x), static_cast<int>(pos.y),
			static_cast<int>(radius), static_cast<int>(radius),
			0.0f, 0xFF0000FF, kFillModeSolid
		);
	}
}

void EnemyBullet::Reset() {
	pos.x = -100.0f;
	pos.y = -100.0f;
	radius = 8.0f;
	speed = 8.0f;
	isShot = false;
}