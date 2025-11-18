#include <Novice.h>
#include <cmath>
#include <string>
#include <format>
#include "Quaternion.h"

const char kWindowTitle[] = "LC1C_24_ユズリハ_カズマ";

/// クォータニオンの1行表示（背景なし）
void DrawRowQuaternion(int x, int y, const char* label, const Quaternion& q){
	Novice::ScreenPrintf(
		x, y, "%-12s | %6.2f  %6.2f  %6.2f  %6.2f",
		label, q.x, q.y, q.z, q.w
	);
}

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int){

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	
	// クォータニオン計算
	Quaternion q1 = { 2.0f, 3.0f, 4.0f, 1.0f };
	Quaternion q2 = { 1.0f, 3.0f, 5.0f, 2.0f };

	Quaternion identity = Identity();
	Quaternion conj = Conjugate(q1);
	Quaternion inv = Inverse(q1);
	Quaternion norm = Normalize(q1);
	Quaternion mul1 = Multiply(q1, q2);
	Quaternion mul2 = Multiply(q2, q1);
	float q1norm = Norm(q1);


	// ウィンドウの×ボタンが押されるまでループ
	while ( Novice::ProcessMessage() == 0 ) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///


		// 表示座標設定
		int leftX = 40;     // 数値表示
		int rightX = 400;   // ラベル表示
		int y = 40;
		int gap = 24;

		// 計算結果を描画（数値）※すべて事前に計算済みの変数を使用
		Novice::ScreenPrintf(leftX, y + gap * 0, "%6.2f  %6.2f  %6.2f  %6.2f", identity.x, identity.y, identity.z, identity.w);
		Novice::ScreenPrintf(leftX, y + gap * 1, "%6.2f  %6.2f  %6.2f  %6.2f", conj.x, conj.y, conj.z, conj.w);
		Novice::ScreenPrintf(leftX, y + gap * 2, "%6.2f  %6.2f  %6.2f  %6.2f", inv.x, inv.y, inv.z, inv.w);
		Novice::ScreenPrintf(leftX, y + gap * 3, "%6.2f  %6.2f  %6.2f  %6.2f", norm.x, norm.y, norm.z, norm.w);
		Novice::ScreenPrintf(leftX, y + gap * 4, "%6.2f  %6.2f  %6.2f  %6.2f", mul1.x, mul1.y, mul1.z, mul1.w);
		Novice::ScreenPrintf(leftX, y + gap * 5, "%6.2f  %6.2f  %6.2f  %6.2f", mul2.x, mul2.y, mul2.z, mul2.w);
		Novice::ScreenPrintf(leftX, y + gap * 6, "%6.2f", q1norm);

		// ラベル（右側）
		Novice::ScreenPrintf(rightX, y + gap * 0, ": Identity");
		Novice::ScreenPrintf(rightX, y + gap * 1, ": Conjugate");
		Novice::ScreenPrintf(rightX, y + gap * 2, ": Inverse");
		Novice::ScreenPrintf(rightX, y + gap * 3, ": Normalize");
		Novice::ScreenPrintf(rightX, y + gap * 4, ": Multiply(q1, q2)");
		Novice::ScreenPrintf(rightX, y + gap * 5, ": Multiply(q2, q1)");
		Novice::ScreenPrintf(rightX, y + gap * 6, ": Norm");

		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if ( preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0 ) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}