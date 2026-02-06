#include "Bullet.h"

Bullet::Bullet() {
	pos.x = -100.0f;
	pos.y = -100.0f;
	radius = 8.0f;
	speed = 16.0f;
	isShot = false;
}

void Bullet::Shot(Vector2 playerPos) {
	pos = playerPos;
	isShot = true;
}

void Bullet::Update() {
	if (isShot) {
		pos.y -= speed;
		if (pos.y <= 0.0f) {
			isShot = false;
		}
	}
}

void Bullet::Draw() {
	if (isShot) {
		Novice::DrawEllipse(
			static_cast<int>(pos.x), static_cast<int>(pos.y),
			static_cast<int>(radius), static_cast<int>(radius),
			0.0f, 0x000000FF, kFillModeSolid
		);
	}
}

void Bullet::Reset() {
	pos.x = -100.0f;
	pos.y = -100.0f;
	radius = 8.0f;
	speed = 16.0f;
	isShot = false;
}