#include <Novice.h>
#include <cmath>
#include <cstring>

const char kWindowTitle[] = "LE2C_27_ユズリハ_カズマ_MT4";
static const int kRowHeight = 20; // 1行の高さ

// ===== 最小限の型 =====
struct Vector3{ float x, y, z; };
struct Matrix4x4{ float m[4][4]; };
struct Quaternion{ float x, y, z, w; };

// ===== ユーティリティ =====
static inline float Dot(const Vector3& a, const Vector3& b){
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
static inline float Length(const Vector3& v){
    return std::sqrt(Dot(v, v));
}
static inline Vector3 Normalize(const Vector3& v){
    float len = Length(v);
    if ( len <= 0.0f ) return { 0.0f, 0.0f, 0.0f };
    float inv = 1.0f / len;
    return { v.x * inv, v.y * inv, v.z * inv };
}
static inline float Clamp(float x, float a, float b){
    return ( x < a ) ? a : ( x > b ? b : x );
}

// ===== クォータニオン用ユーティリティ =====

// 内積・ノルム
static inline float Dot4(const Quaternion& a, const Quaternion& b){
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}
static inline float Norm(const Quaternion& q){ return std::sqrt(Dot4(q, q)); }

// Identity / 正規化
static inline Quaternion IdentityQuaternion(){ return { 0.0f, 0.0f, 0.0f, 1.0f }; }

static inline Quaternion Normalize(const Quaternion& q){
    float n = Norm(q); if ( n <= 0.0f ) return IdentityQuaternion();
    float inv = 1.0f / n; return { q.x * inv, q.y * inv, q.z * inv, q.w * inv };
}

// 任意軸回転を表すQuaternionの生成
static inline Quaternion MakeRotateAxisAngleQuaternion(const Vector3& axisRaw, float angle){
    Vector3 axis = Normalize(axisRaw);
    float half = 0.5f * angle;
    float s = std::sin(half);
    float c = std::cos(half);
    Quaternion q { axis.x * s, axis.y * s, axis.z * s, c };
    return Normalize(q);
}

// 球面線形補間 Slerp
static inline Quaternion Slerp(const Quaternion& q0, const Quaternion& q1, float t){
    // 内積
    float dot = Dot4(q0, q1);
    // 最短経路に揃える
    Quaternion q1p = q1;
    if ( dot < 0.0f ) {
        dot = -dot;
        q1p = { -q1.x, -q1.y, -q1.z, -q1.w };
    }

    // 角度が非常に小さい→数値安定のためLerpで近似
    const float EPS = 1e-6f;
    if ( 1.0f - dot < 1e-5f ) {
        float s0 = 1.0f - t;
        float s1 = t;
        Quaternion q {
            s0 * q0.x + s1 * q1p.x,
            s0 * q0.y + s1 * q1p.y,
            s0 * q0.z + s1 * q1p.z,
            s0 * q0.w + s1 * q1p.w
        };
        return Normalize(q);
    }

    // 一般式
    float theta = std::acos(Clamp(dot, -1.0f, 1.0f));
    float sinTheta = std::sin(theta);
    float s0 = std::sin(( 1.0f - t ) * theta) / ( sinTheta + EPS );
    float s1 = std::sin(t * theta) / ( sinTheta + EPS );

    Quaternion q {
        s0 * q0.x + s1 * q1p.x,
        s0 * q0.y + s1 * q1p.y,
        s0 * q0.z + s1 * q1p.z,
        s0 * q0.w + s1 * q1p.w
    };
    return Normalize(q);
}

// 1行で表示（左：値、右：ラベル）
static void QuatScreenPrintf(int x, int y, const Quaternion& q, const char* label){
    Novice::ScreenPrintf(x, y, "% .2f % .2f % .2f % .2f", q.x, q.y, q.z, q.w);
    Novice::ScreenPrintf(x + 260, y, ": %s", label);
}

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int){
    // ライブラリの初期化
    Novice::Initialize(kWindowTitle, 1280, 720);

    // キー入力結果を受け取る箱
    char keys[256] = { 0 };
    char preKeys[256] = { 0 };

    // ===== 初期値の設定（スライドのコードと同一） =====
    Quaternion rotation0 = MakeRotateAxisAngleQuaternion({ 0.71f, 0.71f, 0.0f }, 0.3f);
    Quaternion rotation1 = MakeRotateAxisAngleQuaternion({ 0.71f, 0.0f, 0.71f }, 3.141592f);

    // ===== Slerp の計算 =====
    Quaternion interpolate0 = Slerp(rotation0, rotation1, 0.0f);
    Quaternion interpolate1 = Slerp(rotation0, rotation1, 0.3f);
    Quaternion interpolate2 = Slerp(rotation0, rotation1, 0.5f);
    Quaternion interpolate3 = Slerp(rotation0, rotation1, 0.7f);
    Quaternion interpolate4 = Slerp(rotation0, rotation1, 1.0f);

    // ウィンドウの×ボタンが押されるまでループ
    while ( Novice::ProcessMessage() == 0 ) {
        // フレームの開始
        Novice::BeginFrame();

        // キー入力を受け取る
        std::memcpy(preKeys, keys, 256);
        Novice::GetHitKeyStateAll(keys);
        
        /// 
        /// ↓描画処理ここから 
        /// 

        // 画面左上(0, 0)から結果だけを表示
        int startX = 0;
        int startY = 0;

        QuatScreenPrintf(startX, startY + kRowHeight * 0, interpolate0, "interpolate0, Slerp(q0, q1, 0.0f)");
        QuatScreenPrintf(startX, startY + kRowHeight * 1, interpolate1, "interpolate1, Slerp(q0, q1, 0.3f)");
        QuatScreenPrintf(startX, startY + kRowHeight * 2, interpolate2, "interpolate2, Slerp(q0, q1, 0.5f)");
        QuatScreenPrintf(startX, startY + kRowHeight * 3, interpolate3, "interpolate3, Slerp(q0, q1, 0.7f)");
        QuatScreenPrintf(startX, startY + kRowHeight * 4, interpolate4, "interpolate4, Slerp(q0, q1, 1.0f)");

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