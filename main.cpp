#include <Novice.h>
#include <cmath>
#include <cassert>
#include <algorithm>
#include <numbers>

const char kWindowTitle[] = "LE2C_27_ユズリハ_カズマ";
const int kRowHeight = 20;
const int kColumnWidth = 80;

// 3次元ベクトル
struct Vector3{
    float x, y, z;
};

// 4x4行列
struct Matrix4x4{
    float m[4][4];
};

// ---------------------------
// ベクトル演算
// ---------------------------
inline Vector3 operator/(const Vector3& v, float s){
    return { v.x / s, v.y / s, v.z / s };
}

inline Vector3 operator-(const Vector3& v){
    return { -v.x, -v.y, -v.z };
}

float Length(const Vector3& v){
    return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

Vector3 Normalize(const Vector3& v){
    float len = Length(v);
    if ( len != 0 ) { return v / len; }
    return v;
}

float Dot(const Vector3& v1, const Vector3& v2){
    return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

Vector3 Cross(const Vector3& v1, const Vector3& v2){
    return {
        v1.y * v2.z - v1.z * v2.y,
        v1.z * v2.x - v1.x * v2.z,
        v1.x * v2.y - v1.y * v2.x
    };
}

// ---------------------------
// 行列関連
// ---------------------------
Matrix4x4 Identity(){
    Matrix4x4 result {};
    for ( int i = 0; i < 4; ++i ) {
        for ( int j = 0; j < 4; ++j ) {
            result.m[i][j] = ( i == j ) ? 1.0f : 0.0f;
        }
    }
    return result;
}

Matrix4x4 MakeAxisAngle(const Vector3& axis, float angle){
    Matrix4x4 r = Identity();
    Vector3 a = Normalize(axis);
    float c = std::cos(angle), s = std::sin(angle), omc = 1.0f - c;

    r.m[0][0] = c + a.x * a.x * omc;
    r.m[0][1] = a.x * a.y * omc - a.z * s;
    r.m[0][2] = a.x * a.z * omc + a.y * s;

    r.m[1][0] = a.y * a.x * omc + a.z * s;
    r.m[1][1] = c + a.y * a.y * omc;
    r.m[1][2] = a.y * a.z * omc - a.x * s;

    r.m[2][0] = a.z * a.x * omc - a.y * s;
    r.m[2][1] = a.z * a.y * omc + a.x * s;
    r.m[2][2] = c + a.z * a.z * omc;
    return r;
}
// 行列表示
void MatrixScreenPrint(int x, int y, const Matrix4x4& matrix, const char* label){
    Novice::ScreenPrintf(x, y, "%s", label);
    for ( int row = 0; row < 4; ++row ) {
        for ( int column = 0; column < 4; ++column ) {
            Novice::ScreenPrintf(x + column * kColumnWidth,
                y + ( row + 1 ) * kRowHeight,
                "%8.3f", matrix.m[row][column]);
        }
    }
}

// ---------------------------
// DirectionToDirection
// ---------------------------
Matrix4x4 DirectionToDirection(const Vector3& from, const Vector3& to){
    Vector3 f = Normalize(from);
    Vector3 t = Normalize(to);

    // 無効な入力なら単位行列
    if ( Length(f) < 1e-6f || Length(t) < 1e-6f ) {
        return Identity();
    }

    Vector3 axis = Cross(f, t);
    float axisLen = Length(axis);
    float dot = Dot(f, t);

    // 同方向 or 反対方向
    if ( axisLen < 1e-6f ) {
        if ( dot > 0.999999f ) {
            return Identity();
        } else {
            // 正反対：任意の垂直軸で180度回転
            Vector3 ortho = ( std::fabs(f.x) < 0.9f ) ? Vector3 { 1, 0, 0 } : Vector3 { 0, 1, 0 };
            Vector3 axis180 = Normalize(ortho);
            float angle = std::numbers::pi_v<float>;
            return MakeAxisAngle(axis180, angle);
        }
    }

    axis = axis / axisLen;
    float angle = std::acos(std::clamp(dot, -1.0f, 1.0f));
    return MakeAxisAngle(axis, angle);
}

// ---------------------------
// WinMain
// ---------------------------
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int){
    Novice::Initialize(kWindowTitle, 1280, 720);

    char keys[256] = { 0 };
    char preKeys[256] = { 0 };

    Vector3 from0 = Normalize(Vector3 { 1.0f, 0.7f, 0.5f });
    Vector3 to0 = -from0;

    Vector3 from1 = Normalize(Vector3 { -0.6f, 0.9f, 0.2f });
    Vector3 to1 = Normalize(Vector3 { 0.4f, 0.7f, -0.5f });

    Matrix4x4 rotateMatrix0 = DirectionToDirection(
        Normalize(Vector3 { 1.0f, 0.0f, 0.0f }),
        Normalize(Vector3 { -1.0f, 0.0f, 0.0f })
    );

    Matrix4x4 rotateMatrix1 = DirectionToDirection(from0, to0);
    Matrix4x4 rotateMatrix2 = DirectionToDirection(from1, to1);

    while ( Novice::ProcessMessage() == 0 ) {
        Novice::BeginFrame();
        memcpy(preKeys, keys, 256);

        MatrixScreenPrint(0, kRowHeight * 0, rotateMatrix0, "rotateMatrix0");
        MatrixScreenPrint(0, kRowHeight * 5, rotateMatrix1, "rotateMatrix1");
        MatrixScreenPrint(0, kRowHeight * 10, rotateMatrix2, "rotateMatrix2");

        Novice::EndFrame();

        if ( preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0 ) {
            break;
        }
    }

    Novice::Finalize();
    return 0;
}
