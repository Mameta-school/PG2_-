#include "Enemy.h"

Enemy::Enemy() {
	pos.x = 640.0f;
	pos.y = 100.0f;
	radius = 16.0f;
	speed = 8.0f;
	respawnTimer = 0;
	shootTimer = 0;
	isAlive = true;
}

void Enemy::Update() {
	if (isAlive) {
		pos.x += speed;
		if (pos.x - radius <= 0.0f || pos.x + radius >= 1280.0f) {
			speed *= -1;
		}

		shootTimer++;
		if (shootTimer >= 90) {
			if (!bullet_.GetIsShot()) {
				bullet_.Shot(pos);
			}
			shootTimer = 0;
		}
	} else {
		respawnTimer++;
		if (respawnTimer >= 180) {
			Respawn();
		}
	}
	bullet_.Update();
}

void Enemy::Respawn() {
	isAlive = true;
	respawnTimer = 0;
	shootTimer = 0;
}

void Enemy::Draw() {
	bullet_.Draw();
	if (isAlive) {
		Novice::DrawEllipse(
			static_cast<int>(pos.x), static_cast<int>(pos.y),
			static_cast<int>(radius), static_cast<int>(radius),
			0.0f, 0xFF0000FF, kFillModeSolid
		);
	}
}

void Enemy::Reset() {
	bullet_.Reset();
	pos.x = 640.0f;
	pos.y = 100.0f;
	radius = 16.0f;
	speed = 8.0f;
	respawnTimer = 0;
	shootTimer = 0;
	isAlive = true;
}