#include <Novice.h>
#include <cmath>
#include <cstring>

const char kWindowTitle[] = "LE2C_27_ユズリハ_カズマ_MT4";
static const int kRowHeight = 20; // 1行の高さ

// ===== 最小限の型 =====
struct Vector3{ float x, y, z; };
struct Matrix4x4{ float m[4][4]; };

// ===== ユーティリティ =====
static inline float Dot(const Vector3& a, const Vector3& b){
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
static inline Vector3 Cross(const Vector3& a, const Vector3& b){
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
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

static inline Matrix4x4 Identity4x4(){
    Matrix4x4 A {};
    for ( int i = 0; i < 4; ++i ) A.m[i][i] = 1.0f;
    return A;
}

// ===== 任意軸回転行列：Rodriguesの回転公式 =====
Matrix4x4 MakeRotateAxisAngle(const Vector3& axisRaw, float angle){
    const Vector3 a = Normalize(axisRaw);
    const float x = a.x, y = a.y, z = a.z;
    const float c = std::cos(angle);
    const float s = std::sin(angle);
    const float t = 1.0f - c;

    Matrix4x4 R = Identity4x4();

    R.m[0][0] = t * x * x + c;     R.m[0][1] = t * x * y + s * z; R.m[0][2] = t * x * z - s * y; R.m[0][3] = 0.0f;
    R.m[1][0] = t * y * x - s * z; R.m[1][1] = t * y * y + c;     R.m[1][2] = t * y * z + s * x; R.m[1][3] = 0.0f;
    R.m[2][0] = t * z * x + s * y; R.m[2][1] = t * z * y - s * x; R.m[2][2] = t * z * z + c;     R.m[2][3] = 0.0f;
    R.m[3][0] = 0.0f;              R.m[3][1] = 0.0f;              R.m[3][2] = 0.0f;              R.m[3][3] = 1.0f;

    return R;
}

// ===== ある方向 from を ある方向 to へ向ける回転行列 =====
Matrix4x4 DirectionToDirection(const Vector3& fromRaw, const Vector3& toRaw){
    const float EPS = 1e-6f;
    const float PI = 3.14159265358979323846f;

    // 単位ベクトル化
    Vector3 from = Normalize(fromRaw);
    Vector3 to = Normalize(toRaw);

    // 角度の余弦（内積）を計算しクランプ
    float d = Clamp(Dot(from, to), -1.0f, 1.0f);

    // 同方向（角度 ≈ 0）→ 単位行列
    if ( std::fabs(d - 1.0f) <= 1e-6f ) {
        return Identity4x4();
    }

    // 正反対（角度 ≈ π）→ from と直交する“決め打ち軸”で 180 度回転
    if ( std::fabs(d + 1.0f) <= 1e-6f ) {

        // 参照軸を固定（Z を優先、Z とほぼ平行なら Y）
        Vector3 ref = ( std::fabs(from.z) < 0.999f ) ? Vector3 { 0.0f, 0.0f, 1.0f }
        : Vector3 { 0.0f, 1.0f, 0.0f };

        // from と直交する軸（順序は cross(ref, from) で統一）
        Vector3 axis = Normalize(Cross(ref, from));

        return MakeRotateAxisAngle(axis, PI);
    }


    // 一般ケース：軸 = from × to、角度 = acos(dot)
    Vector3 axis = Cross(from, to);
    if ( Length(axis) <= EPS ) {
        // 数値的に軸が取りにくいほどほぼ平行 → 回転なしで妥協
        return Identity4x4();
    }
    float angle = std::acos(d);
    return MakeRotateAxisAngle(axis, angle);
}

// 画面に4x4行列を表示（小数3桁）— 整形なし：-0.000 もそのまま出る
void MatrixScreenPrintf(int x, int y, const Matrix4x4& M, const char* title){
    Novice::ScreenPrintf(x, y + kRowHeight * 0, "%s", title);
    Novice::ScreenPrintf(x, y + kRowHeight * 1, "%.3f %.3f %.3f %.3f",
        M.m[0][0], M.m[0][1], M.m[0][2], M.m[0][3]);
    Novice::ScreenPrintf(x, y + kRowHeight * 2, "%.3f %.3f %.3f %.3f",
        M.m[1][0], M.m[1][1], M.m[1][2], M.m[1][3]);
    Novice::ScreenPrintf(x, y + kRowHeight * 3, "%.3f %.3f %.3f %.3f",
        M.m[2][0], M.m[2][1], M.m[2][2], M.m[2][3]);
    Novice::ScreenPrintf(x, y + kRowHeight * 4, "%.3f %.3f %.3f %.3f",
        M.m[3][0], M.m[3][1], M.m[3][2], M.m[3][3]);
}


// ===== 最小限のクォータニオン =====
struct Quaternion{ float x, y, z, w; };

// 内積・ノルム
static inline float Dot4(const Quaternion& a, const Quaternion& b){
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}
static inline float Norm(const Quaternion& q){ return std::sqrt(Dot4(q, q)); }

// Identity / 共役 / 正規化 / 逆元
static inline Quaternion IdentityQuaternion(){ return { 0.0f, 0.0f, 0.0f, 1.0f }; }
static inline Quaternion Conjugate(const Quaternion& q){ return { -q.x, -q.y, -q.z, q.w }; }
static inline Quaternion Normalize(const Quaternion& q){
    float n = Norm(q); if ( n <= 0.0f ) return IdentityQuaternion();
    float inv = 1.0f / n; return { q.x * inv, q.y * inv, q.z * inv, q.w * inv };
}
static inline Quaternion Inverse(const Quaternion& q){
    float n2 = Dot4(q, q); if ( n2 <= 0.0f ) return IdentityQuaternion();
    Quaternion c = Conjugate(q); float inv = 1.0f / n2;
    return { c.x * inv, c.y * inv, c.z * inv, c.w * inv };
}

// Hamilton積
static inline Quaternion Multiply(const Quaternion& lhs, const Quaternion& rhs){
    float x = lhs.w * rhs.x + rhs.w * lhs.x + ( lhs.y * rhs.z - lhs.z * rhs.y );
    float y = lhs.w * rhs.y + rhs.w * lhs.y + ( lhs.z * rhs.x - lhs.x * rhs.z );
    float z = lhs.w * rhs.z + rhs.w * lhs.z + ( lhs.x * rhs.y - lhs.y * rhs.x );
    float w = lhs.w * rhs.w - ( lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z );
    return { x, y, z, w };
}

// 3Dベクトルを4x4行列で変換（行優先 × 列ベクトル相当）
// v' = M * (x, y, z, 1)
static inline Vector3 Transform(const Vector3& v, const Matrix4x4& M){
    float x = v.x * M.m[0][0] + v.y * M.m[0][1] + v.z * M.m[0][2] + M.m[0][3];
    float y = v.x * M.m[1][0] + v.y * M.m[1][1] + v.z * M.m[1][2] + M.m[1][3];
    float z = v.x * M.m[2][0] + v.y * M.m[2][1] + v.z * M.m[2][2] + M.m[2][3];
    float w = v.x * M.m[3][0] + v.y * M.m[3][1] + v.z * M.m[3][2] + M.m[3][3];
    if ( w != 0.0f && w != 1.0f ) { x /= w; y /= w; z /= w; }
    return { x, y, z };
}


// 1行で表示（左：値、右：ラベル）
static void QuatScreenPrintf(int x, int y, const Quaternion& q, const char* label){
    Novice::ScreenPrintf(x, y, "% .2f % .2f % .2f % .2f", q.x, q.y, q.z, q.w);
    Novice::ScreenPrintf(x + 260, y, ": %s", label);
}
static void FloatScreenPrintf(int x, int y, float v, const char* label){
    Novice::ScreenPrintf(x, y, "% .2f", v);
    Novice::ScreenPrintf(x + 260, y, ": %s", label);
}

static void VectorScreenPrintf(int x, int y, const Vector3& v, const char* label){
    Novice::ScreenPrintf(x, y, "% .2f % .2f % .2f", v.x, v.y, v.z);
    Novice::ScreenPrintf(x + 260, y, ": %s", label);
}

// ===== クォータニオン =====

// 任意軸回転を表すQuaternionの生成
//  axis：回転軸（正規化は関数内で行う）
//  angle：回転角（ラジアン）
static inline Quaternion MakeRotateAxisAngleQuaternion(const Vector3& axisRaw, float angle){
    Vector3 axis = Normalize(axisRaw);
    // 半角を使う
    float half = 0.5f * angle;
    float s = std::sin(half);
    float c = std::cos(half);
    // v = axis * sin(θ/2), w = cos(θ/2)
    Quaternion q { axis.x * s, axis.y * s, axis.z * s, c };
    return Normalize(q); // 数値安定のため正規化して返す
}

// ベクトルをQuaternionで回転させる
//  v' = q * (v,0) * q^{-1}
static inline Vector3 RotateVector(const Vector3& v, const Quaternion& quaternion){
    Quaternion q = Normalize(quaternion);
    Quaternion p { v.x, v.y, v.z, 0.0f };
    Quaternion r = Multiply(Multiply(q, p), Inverse(q));
    return { r.x, r.y, r.z };
}

// Quaternionから回転行列を作る（右手/左手どちらでも使える標準形）
//  4x4の回転行列（平行移動0, 右下は1）
static inline Matrix4x4 MakeRotateMatrix(const Quaternion& quaternion){
    Quaternion q = Normalize(quaternion);
    float x = q.x, y = q.y, z = q.z, w = q.w;

    float xx = x * x, yy = y * y, zz = z * z;
    float xy = x * y, xz = x * z, yz = y * z;
    float wx = w * x, wy = w * y, wz = w * z;

    Matrix4x4 M = Identity4x4();
    // 列ベクトル/行ベクトルどちらの表記でも使える一般形
    // ここではあなたの他の行列と合わせて「行優先・右下=1」の形で埋める
    M.m[0][0] = 1.0f - 2.0f * ( yy + zz );
    M.m[0][1] = 2.0f * ( xy + wz );
    M.m[0][2] = 2.0f * ( xz - wy );
    M.m[0][3] = 0.0f;

    M.m[1][0] = 2.0f * ( xy - wz );
    M.m[1][1] = 1.0f - 2.0f * ( xx + zz );
    M.m[1][2] = 2.0f * ( yz + wx );
    M.m[1][3] = 0.0f;

    M.m[2][0] = 2.0f * ( xz + wy );
    M.m[2][1] = 2.0f * ( yz - wx );
    M.m[2][2] = 1.0f - 2.0f * ( xx + yy );
    M.m[2][3] = 0.0f;

    M.m[3][0] = 0.0f;
    M.m[3][1] = 0.0f;
    M.m[3][2] = 0.0f;
    M.m[3][3] = 1.0f;

    return M;
}

// 球面線形補間 Slerp
//  q0, q1 は（理想的には）単位Quatを想定。t∈[0,1]。
//  近接（角度がごく小さい）では Lerp→Normalize で安定化。
static inline Quaternion Slerp(const Quaternion& q0, const Quaternion& q1, float t){
    // 内積
    float dot = Dot4(q0, q1);
    // 最短経路に揃える（内積が負なら片方の符号を反転）
    Quaternion q1p = q1;
    if ( dot < 0.0f ) {
        dot = -dot;
        q1p = { -q1.x, -q1.y, -q1.z, -q1.w };
    }

    // 角度が非常に小さい→数値安定のためLerpで近似し正規化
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
    return Normalize(q); // 繰り返し使用での誤差蓄積を抑える
}






// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int){
    // ライブラリの初期化
    Novice::Initialize(kWindowTitle, 1280, 720);

    // キー入力結果を受け取る箱
    char keys[256] = { 0 };
    char preKeys[256] = { 0 };

    // ===== テストケースの定義 =====
    Vector3 from0 = Normalize(Vector3 { 1.0f, 0.7f, 0.5f });
    Vector3 to0 = { -from0.x, -from0.y, -from0.z };          // 反転（正反対）
    Vector3 from1 = Normalize(Vector3 { -0.6f, 0.9f, 0.2f });
    Vector3 to1 = Normalize(Vector3 { 0.4f, 0.7f,-0.5f });

    // +X → -X（正反対）・ from0→to0（正反対）・ from1→to1（一般）
    Matrix4x4 rotateMatrix0 = DirectionToDirection(
        Normalize(Vector3 { 1.0f, 0.0f, 0.0f }),
        Normalize(Vector3 { -1.0f, 0.0f, 0.0f })
    );
    Matrix4x4 rotateMatrix1 = DirectionToDirection(from0, to0);
    Matrix4x4 rotateMatrix2 = DirectionToDirection(from1, to1);

    // ===== Quaternion のテスト入力 =====
    Quaternion q1 = { 2.0f, 3.0f, 4.0f, 1.0f };
    Quaternion q2 = { 1.0f, 3.0f, 5.0f, 2.0f };

    // ===== スライドと同じ検証セット =====
    Quaternion rotation =
        MakeRotateAxisAngleQuaternion(Normalize(Vector3 { 1.0f, 0.4f, -0.2f }), 0.45f);
    Vector3 pointY { 2.1f, -0.9f, 1.3f };
    Matrix4x4 rotateMatrix = MakeRotateMatrix(rotation);
    Vector3 rotateByQuaternion = RotateVector(pointY, rotation);
    Vector3 rotateByMatrix = Transform(pointY, rotateMatrix);

    // ===== Slerp 検証用 =====
    Quaternion rotation0 = MakeRotateAxisAngleQuaternion({ 0.71f, 0.71f, 0.0f }, 0.3f);
    Quaternion rotation1 = MakeRotateAxisAngleQuaternion({ 0.71f, 0.0f, 0.71f }, 3.141592f);

    Quaternion interpolate0 = Slerp(rotation0, rotation1, 0.0f);
    Quaternion interpolate1 = Slerp(rotation0, rotation1, 0.3f);
    Quaternion interpolate2 = Slerp(rotation0, rotation1, 0.5f);
    Quaternion interpolate3 = Slerp(rotation0, rotation1, 0.7f);
    Quaternion interpolate4 = Slerp(rotation0, rotation1, 1.0f);



    // 事前計算
    Quaternion identity = IdentityQuaternion();
    Quaternion conj = Conjugate(q1);
    Quaternion inv = Inverse(q1);
    Quaternion normal = Normalize(q1);
    Quaternion mul1 = Multiply(q1, q2);
    Quaternion mul2 = Multiply(q2, q1);
    float      norm = Norm(q1);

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

        /// 
        /// ↑描画処理ここまで 
        /// 

        /// 
        /// ↓描画処理ここから
        /// 

        MatrixScreenPrintf(0, 0, rotateMatrix0, "rotateMatrix0");
        MatrixScreenPrintf(0, kRowHeight * 5, rotateMatrix1, "rotateMatrix1");
        MatrixScreenPrintf(0, kRowHeight * 10, rotateMatrix2, "rotateMatrix2");



        // Quaternion（行列のさらに下に1行ずつ）
        int baseY = kRowHeight * 16; // 被らないよう少し下げる
        QuatScreenPrintf(0, baseY + kRowHeight * 0, identity, "Identity");
        QuatScreenPrintf(0, baseY + kRowHeight * 1, conj, "Conjugate");
        QuatScreenPrintf(0, baseY + kRowHeight * 2, inv, "Inverse");
        QuatScreenPrintf(0, baseY + kRowHeight * 3, normal, "Normalize");
        QuatScreenPrintf(0, baseY + kRowHeight * 4, mul1, "Multiply(q1, q2)");
        QuatScreenPrintf(0, baseY + kRowHeight * 5, mul2, "Multiply(q2, q1)");
        FloatScreenPrintf(0, baseY + kRowHeight * 6, norm, "Norm");


        // —— 右カラム：スライドと同じ並び（行番号も合わせて出力）——
        QuatScreenPrintf(600, kRowHeight * 0, rotation, "rotation");
        MatrixScreenPrintf(600, kRowHeight * 1, rotateMatrix, "rotateMatrix");
        VectorScreenPrintf(600, kRowHeight * 6, rotateByQuaternion, "rotateByQuaternion");
        VectorScreenPrintf(600, kRowHeight * 7, rotateByMatrix, "rotateByMatrix");

        // Slerp 結果を列挙
        int slerpBaseY = kRowHeight * 12;  // 位置は状況に合わせて調整可
        QuatScreenPrintf(600, slerpBaseY + kRowHeight * 0, interpolate0, "interpolate0, Slerp(q0, q1, 0.0f)");
        QuatScreenPrintf(600, slerpBaseY + kRowHeight * 1, interpolate1, "interpolate1, Slerp(q0, q1, 0.3f)");
        QuatScreenPrintf(600, slerpBaseY + kRowHeight * 2, interpolate2, "interpolate2, Slerp(q0, q1, 0.5f)");
        QuatScreenPrintf(600, slerpBaseY + kRowHeight * 3, interpolate3, "interpolate3, Slerp(q0, q1, 0.7f)");
        QuatScreenPrintf(600, slerpBaseY + kRowHeight * 4, interpolate4, "interpolate4, Slerp(q0, q1, 1.0f)");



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