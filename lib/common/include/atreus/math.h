#pragma once

#include "atreus/types.h"

#include <cmath>

constexpr f32 PI = 3.1415926535897932384626433f;

// Scalars

inline f32 min(f32 a, f32 b)
{
  return a < b ? a : b;
}

inline f32 max(f32 a, f32 b)
{
  return a > b ? a : b;
}

inline f32 absolute(f32 n)
{
  return n < 0.0f ? -n : n;
}

inline f32 clamp(f32 value, f32 low, f32 high)
{
  return value < low ? low : (value > high ? high : value);
}

inline f32 lerp(f32 a, f32 b, f32 t)
{
  return a + (b - a) * t;
}

inline f32 radians(f32 degrees)
{
  return degrees * (PI / 180.0f);
}

inline f32 degrees(f32 radians)
{
  return radians * (180.0f / PI);
}

inline i32 min_i(i32 a, i32 b)
{
  return a < b ? a : b;
}

inline i32 max(i32 a, i32 b)
{
  return a > b ? a : b;
}

inline u32 min_u(u32 a, u32 b)
{
  return a < b ? a : b;
}

inline u32 max_u(u32 a, u32 b)
{
  return a > b ? a : b;
}

// Vectors

struct Vec2
{
  f32 x = 0.0f;
  f32 y = 0.0f;
};

struct Vec3
{
  f32 x = 0.0f;
  f32 y = 0.0f;
  f32 z = 0.0f;
};

struct Vec4
{
  f32 x = 0.0f;
  f32 y = 0.0f;
  f32 z = 0.0f;
  f32 w = 0.0f;
};

struct uVec2
{
  u32 x = 0;
  u32 y = 0;
};

inline Vec2 operator+(Vec2 v, f32 s)
{
  return {v.x + s, v.y + s};
}

inline Vec2 operator-(Vec2 v, f32 s)
{
  return {v.x - s, v.y - s};
}

inline Vec2 operator*(Vec2 v, f32 s)
{
  return {v.x * s, v.y * s};
}

inline Vec2 operator/(Vec2 v, f32 s)
{
  return {v.x / s, v.y / s};
}

inline Vec2 operator+(Vec2 a, Vec2 b)
{
  return {a.x + b.x, a.y + b.y};
}

inline Vec2 operator-(Vec2 a, Vec2 b)
{
  return {a.x - b.x, a.y - b.y};
}

inline Vec2 operator*(Vec2 a, Vec2 b)
{
  return {a.x * b.x, a.y * b.y};
}

inline Vec2 operator/(Vec2 a, Vec2 b)
{
  return {a.x / b.x, a.y / b.y};
}

inline Vec2 &operator+=(Vec2 &a, Vec2 b)
{
  a.x += b.x;
  a.y += b.y;
  return a;
}

inline Vec2 &operator-=(Vec2 &a, Vec2 b)
{
  a.x -= b.x;
  a.y -= b.y;
  return a;
}

inline Vec2 &operator*=(Vec2 &v, f32 s)
{
  v.x *= s;
  v.y *= s;
  return v;
}

inline Vec2 &operator/=(Vec2 &v, f32 s)
{
  v.x /= s;
  v.y /= s;
  return v;
}

inline Vec2 &operator*=(Vec2 &a, Vec2 b)
{
  a.x *= b.x;
  a.y *= b.y;
  return a;
}

inline Vec2 &operator/=(Vec2 &a, Vec2 b)
{
  a.x /= b.x;
  a.y /= b.y;
  return a;
}

inline f32 dot(Vec2 a, Vec2 b)
{
  return a.x * b.x + a.y * b.y;
}

inline f32 magnitude(Vec2 v)
{
  return sqrt(v.x * v.x + v.y * v.y);
}

inline Vec3 operator+(Vec3 v, f32 s)
{
  return {v.x + s, v.y + s, v.z + s};
}

inline Vec3 operator-(Vec3 v, f32 s)
{
  return {v.x - s, v.y - s, v.z - s};
}

inline Vec3 operator*(Vec3 v, f32 s)
{
  return {v.x * s, v.y * s, v.z * s};
}

inline Vec3 operator/(Vec3 v, f32 s)
{
  return {v.x / s, v.y / s, v.z / s};
}

inline Vec3 operator+(Vec3 a, Vec3 b)
{
  return {a.x + b.x, a.y + b.y, a.z + b.z};
}

inline Vec3 operator-(Vec3 a, Vec3 b)
{
  return {a.x - b.x, a.y - b.y, a.z - b.z};
}

inline Vec3 operator*(Vec3 a, Vec3 b)
{
  return {a.x * b.x, a.y * b.y, a.z * b.z};
}

inline Vec3 operator/(Vec3 a, Vec3 b)
{
  return {a.x / b.x, a.y / b.y, a.z / b.z};
}

inline Vec3 &operator+=(Vec3 &a, Vec3 b)
{
  a.x += b.x;
  a.y += b.y;
  a.z += b.z;
  return a;
}

inline Vec3 &operator-=(Vec3 &a, Vec3 b)
{
  a.x -= b.x;
  a.y -= b.y;
  a.z -= b.z;
  return a;
}

inline Vec3 &operator*=(Vec3 &v, f32 s)
{
  v.x *= s;
  v.y *= s;
  v.z *= s;
  return v;
}

inline Vec3 &operator/=(Vec3 &v, f32 s)
{
  v.x /= s;
  v.y /= s;
  v.z /= s;
  return v;
}

inline Vec3 &operator*=(Vec3 &a, Vec3 b)
{
  a.x *= b.x;
  a.y *= b.y;
  a.z *= b.z;
  return a;
}

inline Vec3 &operator/=(Vec3 &a, Vec3 b)
{
  a.x /= b.x;
  a.y /= b.y;
  a.z /= b.z;
  return a;
}

inline Vec4 operator+(Vec4 v, f32 s)
{
  return {v.x + s, v.y + s, v.z + s, v.w + s};
}

inline Vec4 operator-(Vec4 v, f32 s)
{
  return {v.x - s, v.y - s, v.z - s, v.w - s};
}

inline Vec4 operator*(Vec4 v, f32 s)
{
  return {v.x * s, v.y * s, v.z * s, v.w * s};
}

inline Vec4 operator/(Vec4 v, f32 s)
{
  return {v.x / s, v.y / s, v.z / s, v.w / s};
}

inline Vec4 operator+(Vec4 a, Vec4 b)
{
  return {a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w};
}

inline Vec4 operator-(Vec4 a, Vec4 b)
{
  return {a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w};
}

inline Vec4 operator*(Vec4 a, Vec4 b)
{
  return {a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w};
}

inline Vec4 operator/(Vec4 a, Vec4 b)
{
  return {a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w};
}

inline Vec4 &operator+=(Vec4 &a, Vec4 b)
{
  a.x += b.x;
  a.y += b.y;
  a.z += b.z;
  a.w += b.w;
  return a;
}

inline Vec4 &operator-=(Vec4 &a, Vec4 b)
{
  a.x -= b.x;
  a.y -= b.y;
  a.z -= b.z;
  a.w -= b.w;
  return a;
}

inline Vec4 &operator*=(Vec4 &v, f32 s)
{
  v.x *= s;
  v.y *= s;
  v.z *= s;
  v.w *= s;
  return v;
}

inline Vec4 &operator/=(Vec4 &v, f32 s)
{
  v.x /= s;
  v.y /= s;
  v.z /= s;
  v.w /= s;
  return v;
}

inline Vec4 &operator*=(Vec4 &a, Vec4 b)
{
  a.x *= b.x;
  a.y *= b.y;
  a.z *= b.z;
  a.w *= b.w;
  return a;
}

inline Vec4 &operator/=(Vec4 &a, Vec4 b)
{
  a.x /= b.x;
  a.y /= b.y;
  a.z /= b.z;
  a.w /= b.w;
  return a;
}

// Matrices

// COLUMN MAJOR!!!
struct Mat3
{
  Vec3 m[3] = {Vec3{1.0f, 0.0f, 0.0f}, Vec3{0.0f, 1.0f, 0.0f}, Vec3{0.0f, 0.0f, 1.0f}};
};

inline Vec3 operator*(Mat3 m, Vec3 v)
{
  Vec3 result;

  result.x = m.m[0].x * v.x + m.m[1].x * v.y + m.m[2].x * v.z;
  result.y = m.m[0].y * v.x + m.m[1].y * v.y + m.m[2].y * v.z;
  result.z = m.m[0].z * v.x + m.m[1].z * v.y + m.m[2].z * v.z;

  return result;
}

inline Mat3 operator*(Mat3 a, Mat3 b)
{
  Mat3 result;

  result.m[0] = a * b.m[0];
  result.m[1] = a * b.m[1];
  result.m[2] = a * b.m[2];

  return result;
}

inline Mat3 mat3_translation(Vec2 translation)
{
  Mat3 result;

  result.m[2].x = translation.x;
  result.m[2].y = translation.y;

  return result;
}

inline Mat3 mat3_scale(Vec2 scale)
{
  Mat3 result;

  result.m[0].x = scale.x;
  result.m[1].y = scale.y;

  return result;
}

inline Mat3 mat3_rotation(f32 angle)
{
  Mat3 result;

  f32 c = cosf(angle);
  f32 s = sinf(angle);

  result.m[0].x = c;
  result.m[0].y = s;
  result.m[1].x = -s;
  result.m[1].y = c;

  return result;
}

// Colors

struct Color
{
  f32 r = 1.0f;
  f32 g = 1.0f;
  f32 b = 1.0f;
  f32 a = 1.0f;
};

constexpr Color WHITE = {1.0f, 1.0f, 1.0f, 1.0f};
constexpr Color BLACK = {0.0f, 0.0f, 0.0f, 1.0f};

// Geometry

struct AABB
{
  Vec2 min = {0, 0};
  Vec2 max = {0, 0};
};

inline bool aabb_intersects(const AABB &a, const AABB &b)
{
  return a.min.x < b.max.x && a.max.x > b.min.x && a.min.y < b.max.y && a.max.y > b.min.y;
}