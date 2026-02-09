#pragma once
#include "Vector2.h"

class Player {
private:
	Vector2 position_;
	float radius_;
	float speed_;
	int isAlive_;

public:
	// コンストラクタ
	Player();

	// メンバ関数 
	void Initialize();            
	void Update(char* keys);      
	void Draw();                  


	Vector2 GetPosition() const { return position_; }
	float GetRadius() const { return radius_; }
	void SetPosition(Vector2 pos) { position_ = pos; } 
};