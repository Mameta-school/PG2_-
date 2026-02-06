#pragma once
#include "Vector2.h"
#include <Novice.h>

class EnemyBullet
{
private:
	Vector2 pos;
	float radius;
	float speed;
	bool isShot;

public:
	EnemyBullet();
	void Shot(Vector2 enemyPos);
	void Update();
	void Draw();
	void Reset();

	Vector2 GetPos() const { return pos; }
	float GetRadius() const { return radius; }
	bool GetIsShot() const { return isShot; }
	void SetIsShot(bool shot) { isShot = shot; }
};