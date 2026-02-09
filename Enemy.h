#pragma once
#include "Vector2.h"
#include "GameStructs.h" 

class Enemy {
private:
	Vector2 position_;
	float radius_;
	float speed_;
	int isAlive_;
	EnemyType type_;
	int hp_;

public:
	Enemy();

	// 初期化・スポーン処理
	void Spawn(float startX, float startY, EnemyType type);

	// 更新
	void Update(float timeScale);

	// 描画
	void Draw();

	// アクセッサ
	bool IsAlive() const { return isAlive_; }
	void SetDead() { isAlive_ = false; } 
	Vector2 GetPosition() const { return position_; }
	float GetRadius() const { return radius_; }
	EnemyType GetType() const { return type_; }

	void OnDamage(int damage);
	int GetHp() const { return hp_; }

	
	void AddPositionX(float amount) { position_.x += amount; }
};