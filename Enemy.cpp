#include "Enemy.h"
#include <Novice.h>

Enemy::Enemy() {
	isAlive_ = false;
	position_ = { 0,0 };
	radius_ = 0;
	speed_ = 0;
	type_ = TYPE_NORMAL;
	hp_ = 0;
}

void Enemy::Spawn(float startX, float startY, EnemyType type) {
	isAlive_ = true;
	position_ = { startX, startY };
	type_ = type;

	if (type_ == TYPE_HARD) {
		radius_ = 30.0f;
		speed_ = 2.0f;
		hp_ = 5;
	}
	else {
		radius_ = 24.0f;
		speed_ = 4.0f;
		hp_ = 1;
	}
}

void Enemy::Update(float timeScale) {
	if (!isAlive_) return;

	position_.x -= speed_ * timeScale;

	// 画面外判定
	if (position_.x < -radius_) {
		isAlive_ = false;
	}
}

void Enemy::OnDamage(int damage) {
	if (!isAlive_) return;
	hp_ -= damage;
}

void Enemy::Draw() {
	if (!isAlive_) return;

	unsigned int color = (type_ == TYPE_HARD) ? 0x0000FFFF : 0xFF0000FF;
	Novice::DrawBox(
		(int)(position_.x - radius_), (int)(position_.y - radius_),
		(int)(radius_ * 2), (int)(radius_ * 2),
		0.0f, color, kFillModeSolid
	);
}