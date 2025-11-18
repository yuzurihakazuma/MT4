#pragma once
#include <cmath>

struct Quaternion{
    float x, y, z, w;   
};

// 単位クォータニオン
Quaternion Identity();

// 共役
Quaternion Conjugate(const Quaternion& q);

// ノルム（長さ）
float Norm(const Quaternion& q);

// 正規化
Quaternion Normalize(const Quaternion& q);

// 逆元
Quaternion Inverse(const Quaternion& q);

// 積（乗算）
Quaternion Multiply(const Quaternion& lhs, const Quaternion& rhs);
