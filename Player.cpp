#include "Player.h"
#include <Novice.h>

Player::Player() {
	Initialize();
}

void Player::Initialize() {
	position_ = { 100.0f, 360.0f };
	radius_ = 16.0f;
	speed_ = 5.0f;
	isAlive_ = true;
}

void Player::Update(char* keys) {
	if (keys[DIK_W]) {
		position_.y -= speed_; 
	}
	if (keys[DIK_S]) {
		position_.y += speed_; 
	}
	if (keys[DIK_A]) {
		position_.x -= speed_; 
	}
	if (keys[DIK_D]) {
		position_.x += speed_; 
	}

	// 画面外制限
	if (position_.x < radius_) {
		position_.x = radius_;
	}
	if (position_.x > 1280 - radius_) {
		position_.x = 1280 - radius_;
	}
	if (position_.y < radius_) {
		position_.y = radius_;
	}
	if (position_.y > 720 - radius_) {
		position_.y = 720 - radius_;
	}
}

void Player::Draw() {
	if (!isAlive_) return;

	Novice::DrawBox(
		(int)(position_.x - radius_), (int)(position_.y - radius_),
		(int)(radius_ * 2), (int)(radius_ * 2),
		0.0f, 0xFFFFFFFF, kFillModeSolid
	);
}