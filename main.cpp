#include <Novice.h>
#include "Player.h"
#include "Enemy.h"
#include "Bullet.h"
#include "EnemyBullet.h"
#include <corecrt_math.h>

const char kWindowTitle[] = "LC1C_02_アメタ_コウキ_タイトル";

#ifdef USE_IMGUI
#include <imgui.h>
#endif

bool CheckCollision(Vector2 pos1, float radius1, Vector2 pos2, float radius2) {
	float dx = pos2.x - pos1.x;
	float dy = pos2.y - pos1.y;
	float distance = sqrtf(dx * dx + dy * dy);
	float radius = radius1 + radius2;

	return distance < radius;
}

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// インスタンス作成
	Player* player = new Player;
	Enemy* enemy = new Enemy;

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	int score = 0;

	enum SCENE {
		SCENE_TITLE,
		SCENE_PLAY,
		SCENE_GAMEOVER
	};

	SCENE scene = SCENE_TITLE;

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		switch (scene) {
		case SCENE_TITLE:
			// すべてリセット
			player->Reset();
			enemy->Reset();
			score = 0;

			// スペースキーでシーンを切り替える
			if (keys[DIK_SPACE] && !preKeys[DIK_SPACE]) {
				scene = SCENE_PLAY;
			}

			Novice::ScreenPrintf(10, 10, "SCENE_TITLE");
			Novice::ScreenPrintf(360, 500, "Press SPACE to Start");
			break;

		case SCENE_PLAY:
			// プレイヤーの更新処理
			player->Update(keys, preKeys);
			// 敵の更新処理
			enemy->Update();

			// 敵とプレイヤーの当たり判定の処理
			if (player->GetIsAlive() && enemy->GetIsAlive()) {
				if (CheckCollision(player->GetPos(), player->GetRadius(), enemy->GetPos(), enemy->GetRadius())) {
					enemy->SetIsAlive(false);
					player->SetIsAlive(false);
				}
			}

			// 敵と弾の当たり判定
			if (enemy->GetIsAlive()) {
				Bullet& bullet = player->GetBullet();
				if (bullet.GetIsShot()) {
					if (CheckCollision(bullet.GetPos(), bullet.GetRadius(), enemy->GetPos(), enemy->GetRadius())) {
						bullet.SetIsShot(false);
						enemy->SetIsAlive(false);
						score += 100;
					}
				}
			}

			// 敵の弾とプレイヤーの当たり判定
			if (player->GetIsAlive()) {
				EnemyBullet& enemyBullet = enemy->GetBullet();
				if (enemyBullet.GetIsShot()) {
					if (CheckCollision(enemyBullet.GetPos(), enemyBullet.GetRadius(), player->GetPos(), player->GetRadius())) {
						enemyBullet.SetIsShot(false);
						player->SetIsAlive(false);
					}
				}
			}

			// プレイヤーが死ぬとシーンが切り替わる
			if (!player->GetIsAlive()) {
				scene = SCENE_GAMEOVER;
			}

			// 敵の描画処理
			enemy->Draw();
			// プレイヤーの描画処理
			player->Draw();

			Novice::ScreenPrintf(10, 10, "SCENE_PLAY");
			if (enemy->GetIsAlive()) {
				Novice::ScreenPrintf(10, 30, "enemy is Alive");
			} else {
				Novice::ScreenPrintf(10, 30, "enemy is die");
			}
			Novice::ScreenPrintf(10, 60, "score: %d", score);
			break;

		case SCENE_GAMEOVER:
			// スペースキーを押してタイトルに戻る
			if (keys[DIK_SPACE] && !preKeys[DIK_SPACE]) {
				scene = SCENE_TITLE;
			}

			Novice::ScreenPrintf(10, 10, "SCENE_GAMEOVER");
			Novice::ScreenPrintf(360, 500, "Press SPACE to Title");
		}

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	delete player;
	delete enemy;

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}