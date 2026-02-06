#pragma once
#include "Vector2.h"
#include "EnemyBullet.h"
#include <Novice.h>

class Enemy
{
private:
	Vector2 pos;
	float radius;
	float speed;
	int respawnTimer;
	int shootTimer;
	bool isAlive;
	EnemyBullet bullet_;

public:
	Enemy();
	void Update();
	void Respawn();
	void Draw();
	void Reset();

	Vector2 GetPos() const { return pos; }
	float GetRadius() const { return radius; }
	bool GetIsAlive() const { return isAlive; }
	void SetIsAlive(bool alive) { isAlive = alive; }
	EnemyBullet& GetBullet() { return bullet_; }
};