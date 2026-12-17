#pragma once
#include <cmath>
#include <algorithm>
#include <cstdint>

struct Vec2 {
    float x = 0.f, y = 0.f;
    Vec2() = default;
    Vec2(float x_, float y_) : x(x_), y(y_) {}
    Vec2 operator+(const Vec2& o) const { return { x + o.x, y + o.y }; }
    Vec2 operator-(const Vec2& o) const { return { x - o.x, y - o.y }; }
    Vec2 operator*(float s) const { return { x * s, y * s }; }
    float length() const { return std::sqrt(x * x + y * y); }
};

struct Vec3 {
    float x = 0.f, y = 0.f, z = 0.f;
    Vec3() = default;
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    Vec3 operator+(const Vec3& o) const { return { x + o.x, y + o.y, z + o.z }; }
    Vec3 operator-(const Vec3& o) const { return { x - o.x, y - o.y, z - o.z }; }
    Vec3 operator*(float s) const { return { x * s, y * s, z * s }; }
    float dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float length() const { return std::sqrt(x * x + y * y + z * z); }
    float distance(const Vec3& o) const { return (*this - o).length(); }
    Vec3 normalized() const {
        float l = length();
        if (l < 1e-6f) return {};
        return { x / l, y / l, z / l };
    }
};

struct Vec4 { float x=0,y=0,z=0,w=0; };

struct Matrix4x4 {
    float m[4][4] = {};
    float* operator[](int i) { return m[i]; }
    const float* operator[](int i) const { return m[i]; }
};

inline bool worldToScreen(const Vec3& world, Vec2& screen, const float matrix[16], int width, int height) {
    // matrix em row-major (view*proj)
    Vec4 clip;
    clip.x = world.x * matrix[0] + world.y * matrix[4] + world.z * matrix[8]  + matrix[12];
    clip.y = world.x * matrix[1] + world.y * matrix[5] + world.z * matrix[9]  + matrix[13];
    clip.z = world.x * matrix[2] + world.y * matrix[6] + world.z * matrix[10] + matrix[14];
    clip.w = world.x * matrix[3] + world.y * matrix[7] + world.z * matrix[11] + matrix[15];

    if (clip.w < 0.1f) return false;
    Vec3 ndc;
    ndc.x = clip.x / clip.w;
    ndc.y = clip.y / clip.w;

    screen.x = (width  / 2.0f * ndc.x) + (ndc.x + width  / 2.0f);
    screen.y = -(height / 2.0f * ndc.y) + (ndc.y + height / 2.0f);

    // correção simples (centro)
    screen.x = (width * 0.5f) + (ndc.x * width * 0.5f);
    screen.y = (height * 0.5f) - (ndc.y * height * 0.5f);
    return true;
}

inline float clampf(float v, float lo, float hi) { return std::max(lo, std::min(hi, v)); }