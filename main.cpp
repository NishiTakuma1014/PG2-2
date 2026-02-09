#include <Novice.h>
#include <stdlib.h> 
#include <time.h> 
#include <cstdio>
#include "GameStructs.h"
#include "Vector2.h"
#include "Math.h"
#include "Player.h" 
#include "Enemy.h"  

void DrawNumber(int x, int y, int number, int* ghNumbers) {
	char str[16];
	sprintf_s(str, "%d", number);
	for (int i = 0; str[i] != '\0'; i++) {
		int n = str[i] - '0';
		Novice::DrawSprite(x + (i * 24), y, ghNumbers[n], 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
	}
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
	Novice::Initialize(kWindowTitle, kScreenWidth, kScreenHeight);
	srand((unsigned int)time(NULL));

	// リソース読み込み
	int ghNumbers[10];
	ghNumbers[0] = Novice::LoadTexture("./Resources/0.png");
	ghNumbers[1] = Novice::LoadTexture("./Resources/1.png");
	ghNumbers[2] = Novice::LoadTexture("./Resources/2.png");
	ghNumbers[3] = Novice::LoadTexture("./Resources/3.png");
	ghNumbers[4] = Novice::LoadTexture("./Resources/4.png");
	ghNumbers[5] = Novice::LoadTexture("./Resources/5.png");
	ghNumbers[6] = Novice::LoadTexture("./Resources/6.png");
	ghNumbers[7] = Novice::LoadTexture("./Resources/7.png");
	ghNumbers[8] = Novice::LoadTexture("./Resources/8.png");
	ghNumbers[9] = Novice::LoadTexture("./Resources/9.png");
	int ghTitle = Novice::LoadTexture("./Resources/title.png");
	int ghUI_Time = Novice::LoadTexture("./Resources/UI2.png");
	int ghUI_Surv = Novice::LoadTexture("./Resources/UI3.png");
	int ghUI_Desc = Novice::LoadTexture("./Resources/UI1.png");
	int ghGameover = Novice::LoadTexture("./Resources/GAMEOVER.png");
	int ghClear = Novice::LoadTexture("./Resources/CLAER1.png");
	int shBGM = Novice::LoadAudio("./Sound/PlayBGM.wav");
	int shShot = Novice::LoadAudio("./Sound/shot1.wav");
	int shBeam = Novice::LoadAudio("./Sound/shot2.wav");
	int playHandleBGM = -1;

	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	GameState currentScene = TITLE;
	int timeLimit = kInitialTime;
	int survivalTimer = 0;


	Player player;
	Bullet bullets[kMaxBullets];
	for (int i = 0; i < kMaxBullets; i++) {
		bullets[i].isAlive = false;
	}

	
	Enemy enemies[kMaxEnemies];


	float enemySpawnTimer = 0.0f;

	
	while (Novice::ProcessMessage() == 0) {
		Novice::BeginFrame();
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		switch (currentScene) {
		case TITLE:
			if (keys[DIK_SPACE] && !preKeys[DIK_SPACE]) {
			
				timeLimit = kInitialTime;
				survivalTimer = 0;
				player.Initialize();

				for (int i = 0; i < kMaxEnemies; i++) {
					enemies[i].SetDead();
				}
				for (int i = 0; i < kMaxBullets; i++) bullets[i].isAlive = false;

				if (!Novice::IsPlayingAudio(playHandleBGM)) {
					playHandleBGM = Novice::PlayAudio(shBGM, true, 0.5f);
				}
				currentScene = PLAY;
			}
			break;

		case PLAY: {
			float timeScale = 1.0f;
			int costPerFrame = 1;

			if (keys[DIK_LSHIFT]) {
				timeScale = 0.2f;
				costPerFrame = 5;
			}

			survivalTimer++;
			if (survivalTimer >= kClearTime) {
				currentScene = CLEAR;
				Novice::StopAudio(playHandleBGM);
				break;
			}

			timeLimit -= costPerFrame;
			if (timeLimit <= 0) {
				timeLimit = 0;
				currentScene = GAMEOVER;
				Novice::StopAudio(playHandleBGM);
			}

			
			player.Update(keys);

			
			if (keys[DIK_SPACE] && !preKeys[DIK_SPACE]) {
				for (int i = 0; i < kMaxBullets; i++) {
					if (!bullets[i].isAlive) {
						bullets[i].isAlive = true;
						bullets[i].position = player.GetPosition();
						bullets[i].speed = 10.0f;
						bullets[i].radius = 8.0f;
						bullets[i].isStrong = false;
						Novice::PlayAudio(shShot, false, 0.3f);
						break;
					}
				}
			}

			// 強力な技 (Zキー)
			if (keys[DIK_Z] && !preKeys[DIK_Z]) {
				int cost = 300;
				if (timeLimit > cost) {
					timeLimit -= cost;
					for (int i = 0; i < kMaxBullets; i++) {
						if (!bullets[i].isAlive) {
							bullets[i].isAlive = true;
							bullets[i].position = player.GetPosition();
							bullets[i].speed = 15.0f;
							bullets[i].radius = 40.0f;
							bullets[i].isStrong = true;
							Novice::PlayAudio(shBeam, false, 0.5f);
							break;
						}
					}
				}
			}

			// 弾の更新 
			for (int i = 0; i < kMaxBullets; i++) {
				if (bullets[i].isAlive) {
					bullets[i].position.x += bullets[i].speed;
					if (bullets[i].position.x > kScreenWidth + bullets[i].radius) {
						bullets[i].isAlive = false;
					}
				}
			}

			// 敵の出現
			enemySpawnTimer += timeScale;
			if (enemySpawnTimer > 60.0f) {
				enemySpawnTimer = 0;
				for (int i = 0; i < kMaxEnemies; i++) {
					if (!enemies[i].IsAlive()) {
						float startY = (float)(rand() % 600 + 60);
						EnemyType type = (rand() % 5 == 0) ? TYPE_HARD : TYPE_NORMAL;
						enemies[i].Spawn((float)kScreenWidth + 32.0f, startY, type);
						break;
					}
				}
			}

			// 敵の移動・判定
			for (int i = 0; i < kMaxEnemies; i++) {
				if (enemies[i].IsAlive()) {
			
					enemies[i].Update(timeScale);

					// プレイヤーとの当たり判定

					float dist = GetDistance(player.GetPosition(), enemies[i].GetPosition());
					if (dist < player.GetRadius() + enemies[i].GetRadius()) {
						enemies[i].SetDead();
						timeLimit -= 1800;
					}

					// 弾 vs 敵
					for (int j = 0; j < kMaxBullets; j++) {
						if (bullets[j].isAlive) {
							float distB = GetDistance(bullets[j].position, enemies[i].GetPosition());
							if (distB < bullets[j].radius + enemies[i].GetRadius()) {

							
								if (enemies[i].GetType() == TYPE_HARD) {
									if (bullets[j].isStrong) {
										enemies[i].OnDamage(999); // 即死
									}
									else {
										bullets[j].isAlive = false;
										enemies[i].AddPositionX(5.0f);
									}
								}
								else {
									enemies[i].OnDamage(1);
								}

								if (enemies[i].GetHp() <= 0) {
									enemies[i].SetDead();
									if (enemies[i].GetType() == TYPE_HARD) timeLimit += 1800;
									else timeLimit += 600;
								}

								if (!bullets[j].isStrong) bullets[j].isAlive = false;
								break;
							}
						}
					}
				}
			}

			// UI描画
			Novice::DrawLine(30, 0, 30, 720, 0xFFFFFFFF);
			if (ghUI_Time != -1) {
				Novice::DrawSprite(10, 2, ghUI_Time, 0.5f, 0.5f, 0.0f, 0xFFFFFFFF);
				DrawNumber(180, 25, timeLimit / 60, ghNumbers);
			}
			if (ghUI_Surv != -1) {
				Novice::DrawSprite(10, 50, ghUI_Surv, 0.5f, 0.5f, 0.0f, 0xFFFFFFFF);
				DrawNumber(180, 75, (kClearTime - survivalTimer) / 60, ghNumbers);
			}
			if (ghUI_Desc != -1) {
				Novice::DrawSprite((int)0.001, (int)0.01f, ghUI_Desc, 1, 1, 0.0f, 0xFFFFFFFF);
			}
			break;
		} // End Case PLAY

		case CLEAR:
			if (keys[DIK_SPACE] && !preKeys[DIK_SPACE]) {
				currentScene = TITLE;
			}
			break;

		case GAMEOVER:
			if (keys[DIK_SPACE] && !preKeys[DIK_SPACE]) {
				currentScene = TITLE;
			}
			break;
		}

		/// ==========================================
		/// ↓ 描画処理 ↓
		/// ==========================================
		switch (currentScene) {
		case TITLE:
			if (ghTitle != -1) Novice::DrawSprite(0, 0, ghTitle, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
			else {
				Novice::DrawBox(0, 0, kScreenWidth, kScreenHeight, 0.0f, 0x000000FF, kFillModeSolid);
				Novice::DrawSprite(580, 360, ghTitle, 0, 0, 0.0f, 0xFFFFFFFF);
			}
			break;

		case PLAY:
			if (keys[DIK_LSHIFT]) {
				Novice::DrawBox(0, 0, kScreenWidth, kScreenHeight, 0.0f, 0x000033FF, kFillModeSolid);
			}

			
			player.Draw();

			// 弾 
			for (int i = 0; i < kMaxBullets; i++) {
				if (bullets[i].isAlive) {
					unsigned int color = bullets[i].isStrong ? 0x00FFFFFF : 0xFFFF00FF;
					Novice::DrawEllipse(
						(int)bullets[i].position.x, (int)bullets[i].position.y,
						(int)bullets[i].radius, (int)bullets[i].radius,
						0.0f, color, kFillModeSolid
					);
				}
			}

			for (int i = 0; i < kMaxEnemies; i++) {
				enemies[i].Draw();
			}

			Novice::DrawLine(30, 0, 30, 720, 0xFFFFFFFF);
			if (ghUI_Desc != -1) Novice::DrawSprite(300, 650, ghUI_Desc, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
			else Novice::DrawSprite(300, 680, ghUI_Desc, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
			break;

		case CLEAR:
			if (ghClear != -1) Novice::DrawSprite(0, 0, ghClear, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
			else Novice::DrawBox(0, 0, kScreenWidth, kScreenHeight, 0.0f, 0x00FF00FF, kFillModeSolid);
			break;

		case GAMEOVER:
			if (ghGameover != -1) Novice::DrawSprite(0, 0, ghGameover, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
			else Novice::DrawBox(0, 0, kScreenWidth, kScreenHeight, 0.0f, 0x000000FF, kFillModeSolid);
			break;
		}

		Novice::EndFrame();
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) break;
	}

	Novice::Finalize();
	return 0;
}