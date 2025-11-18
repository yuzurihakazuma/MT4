#include "Quaternion.h"

// 単位クォータニオン
Quaternion Identity(){
    return { 0.0f, 0.0f, 0.0f, 1.0f };   
}

// 共役（x,y,z を反転）
Quaternion Conjugate(const Quaternion& q){
    return { -q.x, -q.y, -q.z, q.w };
}

// ノルム（長さ）
float Norm(const Quaternion& q){
    return std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
}

// 正規化
Quaternion Normalize(const Quaternion& q){
    float norm = Norm(q);
    if ( norm == 0.0f ) return { 0,0,0,0 };
    return { q.x / norm, q.y / norm, q.z / norm, q.w / norm };
}

// 逆元（共役 / |q|²）
Quaternion Inverse(const Quaternion& q){
    float normSq = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
    if ( normSq == 0.0f ) return { 0,0,0,0 };
    Quaternion c = Conjugate(q);
    return { c.x / normSq, c.y / normSq, c.z / normSq, c.w / normSq };
}

// 積（乗算）※ x,y,z,w 順に完全対応
Quaternion Multiply(const Quaternion& a, const Quaternion& b){
    return {
        a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,   // x
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,   // y
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,   // z
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z    // w
    };
}
