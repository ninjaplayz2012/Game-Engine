#ifndef VECTOR_CLASS_H
#define VECTOR_CLASS_H

#define _USE_MATH_DEFINES
#include <math.h>
#include <cassert>
#include <initializer_list>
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
    
    float Magnitude() const {
        return sqrt((x * x) + (y * y));
    }
    
    float MagnitudeSquared() const {
        return (x * x) + (y * y);
    }
    
    float Dot(const Vector2d &OtherVector) const {
        return x * OtherVector.x + y * OtherVector.y;
    }
    
    Vector2d Unit() const {
        float Mag = Magnitude();
        
        if (MagnitudeSquared() < 1e-9) {
            return Vector2d(0, 0);
        }
        
        return *this / Mag;
    }
    
    Vector2d Rotate(const float Radians) const {
        float NewX, NewY;
        NewX = x * cosf(Radians) - y * sinf(Radians);
        NewY = x * sinf(Radians) + y * cosf(Radians);

        return Vector2d(NewX, NewY);
    }
    
    Vector2d RotateDegrees(const float Degrees) const {
        return Rotate(Degrees * (static_cast<float>(M_PI) / 180.0f));
    }
    
    Vector2d Lerp(const Vector2d &OtherVector, const float Time) const {
        return *this + (OtherVector - *this) * Time;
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
    
    Vector2d operator*(const float &Number) const {
        return Vector2d(x * Number, y * Number);
    }

    Vector2d operator/(const float &Number) const {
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
    
    Vector2d& operator*=(const float &Number) {
        x *= Number;
        y *= Number;
        return *this;
    }

    Vector2d& operator/=(const float &Number) {
        x /= Number;
        y /= Number;
        return *this;
    }
};

struct Edge2d {
    Vector2d Point1{};
    Vector2d Point2{};

    Edge2d(Vector2d Point1, Vector2d Point2) : Point1(Point1), Point2(Point2) {}
    Edge2d(Vector2d Point1) : Point1(Point1) {}
    Edge2d() = default;

    Vector2d GetEdgeNormal() {
        Vector2d EdgeVector = Point2 - Point1;
        Vector2d NormalVector{-EdgeVector.y, EdgeVector.x};
        
        return NormalVector.Unit();
    }

    Edge2d Lerp(const Edge2d &OtherEdge, const float Time) const {
        Vector2d NewPoint1 = Point1.Lerp(OtherEdge.Point1, Time);
        Vector2d NewPoint2 = Point2.Lerp(OtherEdge.Point2, Time); 

        return Edge2d(NewPoint1, NewPoint2);
    }
};

struct Vector3d {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    
    // Color mapping
    float r = 0.0f;
    float g = 0.0f;
    float b = 0.0f;
    float a = 0.0f;
    bool HasColor = false;
    
    // Texture Mapping
    float TexX = 0.0f;
    float TexY = 0.0f;
    bool HasTex = false;
    
    // Normal Mapping
    float NormalX = 0.0f;
    float NormalY = 0.0f;
    float NormalZ = 0.0f;
    bool HasNormal = false;
    
    // Constructors safely mapping parameters to the right memory slots
    Vector3d(std::initializer_list<float> components) {
        auto it = components.begin();
        switch (components.size()) {
            case 3:
                x = *it++; y = *it++; z = *it;
                break;
            case 5:
                x = *it++; y = *it++; z = *it++;
                TexX = *it++; TexY = *it;
                HasTex = true;
                break;
            case 6:
                x = *it++; y = *it++; z = *it++;
                NormalX = *it++; NormalY = *it++; NormalZ = *it;
                HasNormal = true;
                break;
            case 7:
                x = *it++; y = *it++; z = *it++;
                r = *it++; g = *it++; b = *it++; a = *it;
                HasColor = true;
                break;
            case 8:
                x = *it++; y = *it++; z = *it++;
                TexX = *it++; TexY = *it++;
                NormalX = *it++; NormalY = *it++; NormalZ = *it;
                HasTex = true;
                HasNormal = true;
                break;
            case 10:
                x = *it++; y = *it++; z = *it++;
                r = *it++; g = *it++; b = *it++; a = *it++;
                NormalX = *it++; NormalY = *it++; NormalZ = *it;
                HasColor = true;
                HasNormal = true;
                break;
            default:
                assert(false && "Unsupported Vector3d initializer list size");
                break;
        }
    }

    Vector3d(float x, float y, float z, float r, float g, float b, float a)
        : x(x), y(y), z(z), r(r), g(g), b(b), a(a), HasColor(true) {}

    Vector3d(float x, float y, float z, float r, float g, float b, float a, float NormalX, float NormalY, float NormalZ)
        : x(x), y(y), z(z), r(r), g(g), b(b), a(a), HasColor(true), NormalX(NormalX), NormalY(NormalY), NormalZ(NormalZ), HasNormal(true) {}

    Vector3d(float x, float y, float z, float TexX, float TexY)
        : x(x), y(y), z(z), TexX(TexX), TexY(TexY), HasTex(true) {}

    Vector3d(float x, float y, float z, float TexX, float TexY, float NormalX, float NormalY, float NormalZ)
        : x(x), y(y), z(z), TexX(TexX), TexY(TexY), HasTex(true), NormalX(NormalX), NormalY(NormalY), NormalZ(NormalZ), HasNormal(true) {}

    Vector3d(float x, float y, float z, float NormalX, float NormalY, float NormalZ)
        : x(x), y(y), z(z), NormalX(NormalX), NormalY(NormalY), NormalZ(NormalZ), HasNormal(true) {}
    
    Vector3d(float x, float y, float z)
        : x(x), y(y), z(z) {}
    
    Vector3d() = default;
    
    float Magnitude() const {
        return sqrt((x * x) + (y * y) + (z * z));
    }
    
    Vector3d Unit() const {
        float Mag = Magnitude();
        if (Mag < 1e-9) return Vector3d(0, 0, 0);
        return *this / Mag;
    }
    
    float Dot(const Vector3d &OtherVector) const {
        return x * OtherVector.x + y * OtherVector.y + z * OtherVector.z;
    }
    
    Vector3d Cross(const Vector3d &OtherVector) const {
        return Vector3d(
            (y * OtherVector.z) - (z * OtherVector.y),
            (z * OtherVector.x) - (x * OtherVector.z),
            (x * OtherVector.y) - (y * OtherVector.x)
        );
    }

    // Operator Overloads
    Vector3d operator+(const Vector3d &Other) const { return Vector3d(x + Other.x, y + Other.y, z + Other.z); }
    Vector3d operator-(const Vector3d &Other) const { return Vector3d(x - Other.x, y - Other.y, z - Other.z); }
    Vector3d operator*(const Vector3d &Other) const { return Vector3d(x * Other.x, y * Other.y, z * Other.z); }
    Vector3d operator/(const Vector3d &Other) const { return Vector3d(x / Other.x, y / Other.y, z / Other.z); }
    Vector3d operator*(const float Num) const { return Vector3d(x * Num, y * Num, z * Num); }
    Vector3d operator/(const float Num) const { return Vector3d(x / Num, y / Num, z / Num); }
    
    // Add missing implementations for reference operators if used by physics engine loops:
    Vector3d& operator+=(const Vector3d &Other) { x += Other.x; y += Other.y; z += Other.z; return *this; }
    Vector3d& operator-=(const Vector3d &Other) { x -= Other.x; y -= Other.y; z -= Other.z; return *this; }
    Vector3d& operator*=(const Vector3d &Other) { x *= Other.x; y *= Other.y; z *= Other.z; return *this; }
    Vector3d& operator/=(const Vector3d &Other) { x /= Other.x; y /= Other.y; z /= Other.z; return *this; }
    Vector3d& operator*=(const float Number) { x *= Number; y *= Number; z *= Number; return *this; }
    Vector3d& operator/=(const float Number) { x /= Number; y /= Number; z /= Number; return *this; }
};

struct Edge3d {
    Vector3d Point1{};
    Vector3d Point2{};
    
    Edge3d(Vector3d Point1, Vector3d Point2) : Point1(Point1), Point2(Point2) {}
    Edge3d() = default;
};

#endif