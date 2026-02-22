#ifndef VECTOR_CLASS_H
#define VECTOR_CLASS_H

#define _USE_MATH_DEFINES
#include <math.h>

struct Vector2d {
    double x;
    double y;

    Vector2d(double x, double y) : x(x), y(y) {}
    Vector2d() : x(0.0), y(0.0) {}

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
        y *= Number;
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