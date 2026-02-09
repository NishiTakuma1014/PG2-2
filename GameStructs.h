#pragma once
#include "Vector2.h" 

// ウィンドウ設定
const char kWindowTitle[] = "GC1C_07_time survivor";
const int kScreenWidth = 1280;
const int kScreenHeight = 720;

// ゲーム設定
const int kMaxBullets = 10;
const int kMaxEnemies = 15;
const int kInitialTime = 1800; // 30秒
const int kClearTime = 60 * 60;      // クリア時間

// 敵の種類
enum EnemyType {
	TYPE_NORMAL,
	TYPE_HARD   
};

enum GameState {
	TITLE,
	PLAY,
	GAMEOVER,
	CLEAR
};


struct Bullet {
	Vector2 position;
	float radius;
	float speed;
	int isAlive;
	int isStrong;
};