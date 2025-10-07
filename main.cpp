#include <Novice.h>
#include <cmath>

struct Vector3{ float x, y, z; };
struct Matrix4x4{ float m[4][4]; };

Vector3 Normalize(const Vector3& v){
	float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
	Vector3 result = { 0.0f, 0.0f, 0.0f };
	if ( length != 0.0f ) {
		result.x = v.x / length;
		result.y = v.y / length;
		result.z = v.z / length;
	}
	return result;
}

// 任意軸回転行列を作成する関数 (DirectX/左手座標系スタイル)
Matrix4x4 MakeRotateAxisAngle(const Vector3& axis, float angle){
	Matrix4x4 result = {};
	float c = cosf(angle);
	float s = sinf(angle);
	float oneminusc = 1.0f - c;

	result.m[0][0] = c + axis.x * axis.x * oneminusc;
	result.m[0][1] = axis.y * axis.x * oneminusc + axis.z * s;
	result.m[0][2] = axis.z * axis.x * oneminusc - axis.y * s;
	result.m[0][3] = 0.0f;

	result.m[1][0] = axis.x * axis.y * oneminusc - axis.z * s;
	result.m[1][1] = c + axis.y * axis.y * oneminusc;
	result.m[1][2] = axis.z * axis.y * oneminusc + axis.x * s;
	result.m[1][3] = 0.0f;

	result.m[2][0] = axis.x * axis.z * oneminusc + axis.y * s;
	result.m[2][1] = axis.y * axis.z * oneminusc - axis.x * s;
	result.m[2][2] = c + axis.z * axis.z * oneminusc;
	result.m[2][3] = 0.0f;

	result.m[3][0] = 0.0f;
	result.m[3][1] = 0.0f;
	result.m[3][2] = 0.0f;
	result.m[3][3] = 1.0f;
	return result;
}

// (MatrixScreenPrintf
void MatrixScreenPrintf(int x, int y, const Matrix4x4& matrix, const char* label){
	Novice::ScreenPrintf(x, y, "%s", label);
	for ( int row = 0; row < 4; ++row ) {
		for ( int col = 0; col < 4; ++col ) {
			if ( matrix.m[row][col] >= 0.0f ) {
				Novice::ScreenPrintf(x + col * 80, y + ( row + 1 ) * 20, " %.3f", matrix.m[row][col]);
			} else {
				Novice::ScreenPrintf(x + col * 80, y + ( row + 1 ) * 20, "%.3f", matrix.m[row][col]);
			}
		}
	}
}

const char kWindowTitle[] = "LC1C_24_ユズリハ_カズマ";

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int){

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	// --- 計算 ---
	Vector3 axis = { 1.0f, 1.0f, 1.0f };
	Vector3 normalizedAxis = Normalize(axis);
	float angle = 0.44f; // スライドに書かれている値
	Matrix4x4 rotateMatrix = MakeRotateAxisAngle(normalizedAxis, angle);



	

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

		// ↓描画処理
		MatrixScreenPrintf(50, 50, rotateMatrix, "rotateMatrix");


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