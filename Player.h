#pragma once
#include "Vector2.h"
#include "Bullet.h"
#include <Novice.h>

class Player
{
private:
	Vector2 pos;
	float radius;
	float speed;
	bool isAlive;
	Bullet bullet_;

public:
	Player();
	void Update(char* keys, char* preKeys);
	void Draw();
	void Reset();

	Vector2 GetPos() const { return pos; }
	float GetRadius() const { return radius; }
	bool GetIsAlive() const { return isAlive; }
	void SetIsAlive(bool alive) { isAlive = alive; }
	Bullet& GetBullet() { return bullet_; }
};

