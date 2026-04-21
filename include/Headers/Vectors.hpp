#ifndef VECTOR_CLASS_H
#define VECTOR_CLASS_H

#define _USE_MATH_DEFINES
#include <math.h>
#include <format>
struct Vector2d {
    float x = 0.0f;
    float y = 0.0f;
    
    // Color mapping
    float r = 0.0f;
    float g = 0.0f;
    float b = 0.0f;
    float a = 0.0f;
    bool HasColor = false;
    
    // TextureMapping
    float TexX = 0.0f;
    float TexY = 0.0f;
    bool HasTex = false;
    
    Vector2d(float x, float y, float TexX, float TexY) : x(x), y(y), TexX(TexX), TexY(TexY), HasTex(true), HasColor(false) {}

    Vector2d(float x, float y, float r, float g, float b, float a) : x(x), y(y), r(r), g(g), b(b), a(a), HasColor(true), HasTex(false) {}

    Vector2d(float x, float y) : x(x), y(y), HasColor(false), HasTex(false) {}

    Vector2d() = default;

    double Magnitude() const {
        return sqrt((x * x) + (y * y));
    }

    double Dot(const Vector2d &OtherVector) const {
        return x * OtherVector.x + y * OtherVector.y;
    }

    Vector2d operator+(const Vector2d &OtherVector) const {
        return Vector2d(x + OtherVector.x, y + OtherVector.y);
    }

    Vector2d operator-(const Vector2d &OtherVector) const {
        return Vector2d(x - OtherVector.x, y - OtherVector.y);
    }

    Vector2d operator*(const Vector2d &OtherVector) const {
        return Vector2d(x * OtherVector.x, y * OtherVector.y);
    }

    Vector2d operator/(const Vector2d &OtherVector) const {
        return Vector2d(x / OtherVector.x, y / OtherVector.y);
    }
    
    Vector2d operator*(const double &Number) const {
        return Vector2d(x * Number, y * Number);
    }

    Vector2d operator/(const double &Number) const {
        return Vector2d(x / Number, y / Number);
    }
    
    Vector2d& operator+=(const Vector2d &OtherVector) {
        x += OtherVector.x;
        y += OtherVector.y;
        return *this;
    }

    Vector2d& operator-=(const Vector2d &OtherVector) {
        x -= OtherVector.x;
        y -= OtherVector.y;
        return *this;
    }

    Vector2d& operator*=(const Vector2d &OtherVector) {
        x *= OtherVector.x;
        y *= OtherVector.y;
        return *this;
    }

    Vector2d& operator/=(const Vector2d &OtherVector) {
        x /= OtherVector.x;
        y /= OtherVector.y;
        return *this;
    }
    
    Vector2d& operator*=(const double &Number) {
        x *= Number;
        y *= Number;
        return *this;
    }

    Vector2d& operator/=(const double &Number) {
        x /= Number;
        y /= Number;
        return *this;
    }
    
};

struct Vector3d : Vector2d {
    double z;
    Vector3d(double x, double y, double z) : Vector2d(x, y), z(z) {}
    Vector3d() : Vector2d(0.0, 0.0), z(0.0) {}

    double Magnitude() const {
        return sqrt((x * x) + (y * y) + (z * z));
    }

    double Dot(const Vector3d &OtherVector) const {
        return x * OtherVector.x + y * OtherVector.y + z * OtherVector.z;
    }
    
    Vector3d Cross(const Vector3d &OtherVector) const {
        double CrossX = (y * OtherVector.z) - (z * OtherVector.y);
        double CrossY = (z * OtherVector.x) - (x * OtherVector.z);
        double CrossZ = (x * OtherVector.y) - (y * OtherVector.x);

        return Vector3d(CrossX, CrossY, CrossZ);
    }

    Vector3d operator+(const Vector3d &OtherVector) const {
        return Vector3d(x + OtherVector.x, y + OtherVector.y, z + OtherVector.z);
    }

    Vector3d operator-(const Vector3d &OtherVector) const {
        return Vector3d(x - OtherVector.x, y - OtherVector.y, z - OtherVector.z);
    }

    Vector3d operator*(const Vector3d &OtherVector) const {
        return Vector3d(x * OtherVector.x, y * OtherVector.y, z * OtherVector.z);
    }

    Vector3d operator/(const Vector3d &OtherVector) const {
        return Vector3d(x / OtherVector.x, y / OtherVector.y, z / OtherVector.z);
    }
    
    Vector3d& operator+=(const Vector3d &OtherVector) {
        x += OtherVector.x;
        y += OtherVector.y;
        z += OtherVector.z;
        return *this;
    }

    Vector3d& operator-=(const Vector3d &OtherVector) {
        x -= OtherVector.x;
        y -= OtherVector.y;
        z -= OtherVector.z;
        return *this;
    }

    Vector3d& operator*=(const Vector3d &OtherVector) {
        x *= OtherVector.x;
        y *= OtherVector.y;
        z *= OtherVector.z;
        return *this;
    }

    Vector3d& operator/=(const Vector3d &OtherVector) {
        x /= OtherVector.x;
        y /= OtherVector.y;
        z /= OtherVector.z;
        return *this;
    }
    
    Vector3d& operator*=(const double &Number) {
        x *= Number;
        y *= Number;
        z *= Number;
        return *this;
    }

    Vector3d& operator/=(const double &Number) {
        x /= Number;
        y /= Number;
        z /= Number;
        return *this;
    }
};

#endif