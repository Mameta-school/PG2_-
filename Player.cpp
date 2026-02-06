#include "Player.h"

Player::Player() {
	pos.x = 640.0f;
	pos.y = 360.0f;
	radius = 32.0f;
	speed = 8.0f;
	isAlive = true;
}

void Player::Update(char* keys, char* preKeys) {
	if (isAlive) {
		if (keys[DIK_W]) {
			pos.y -= speed;
		}

		if (keys[DIK_A]) {
			pos.x -= speed;
		}

		if (keys[DIK_S]) {
			pos.y += speed;
		}

		if (keys[DIK_D]) {
			pos.x += speed;
		}

		if (keys[DIK_SPACE] && !preKeys[DIK_SPACE]) {
			if (!bullet_.GetIsShot()) {
				bullet_.Shot(pos);
			}
		}
	}
	bullet_.Update();
}

void Player::Draw() {
	bullet_.Draw();
	if (isAlive) {
		Novice::DrawEllipse(
			static_cast<int>(pos.x), static_cast<int>(pos.y),
			static_cast<int>(radius), static_cast<int>(radius),
			0.0f, 0xFFFFFFFF, kFillModeSolid
		);
	}
}

void Player::Reset() {
	bullet_.Reset();
	pos.x = 640.0f;
	pos.y = 360.0f;
	radius = 32.0f;
	speed = 8.0f;
	isAlive = true;
}