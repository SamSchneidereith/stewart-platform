#pragma once
#include <math.h>

struct Vec3 {
    float x, y, z;

    // Constructors
    constexpr Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    constexpr Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    // Arithmetic
    Vec3 operator+(const Vec3& o) const { return {x+o.x, y+o.y, z+o.z}; }
    Vec3 operator-(const Vec3& o) const { return {x-o.x, y-o.y, z-o.z}; }
    Vec3 operator*(float s)       const { return {x*s,   y*s,   z*s  }; }
    Vec3 operator/(float s)       const { return {x/s,   y/s,   z/s  }; }

    Vec3& operator+=(const Vec3& o) { x+=o.x; y+=o.y; z+=o.z; return *this; }
    Vec3& operator-=(const Vec3& o) { x-=o.x; y-=o.y; z-=o.z; return *this; }
    Vec3& operator*=(float s)       { x*=s;   y*=s;   z*=s;   return *this; }

    // Left-hand scalar multiply
    friend Vec3 operator*(float s, const Vec3& v) { return v * s; }

    // Products
    float dot(const Vec3& o)   const { return x*o.x + y*o.y + z*o.z; }
    Vec3  cross(const Vec3& o) const {
        return {
            y*o.z - z*o.y,
            z*o.x - x*o.z,
            x*o.y - y*o.x
        };
    }

    // Length
    float lengthSq() const { return x*x + y*y + z*z; }
    float length()   const { return sqrtf(lengthSq()); }

    Vec3 normalized() const {
        float len = length();
        if (len < 1e-6f) return {0.0f, 0.0f, 0.0f};
        return *this / len;
    }
};

struct Mat3 {
    float m[3][3];

    // Identity
    static Mat3 identity() {
        Mat3 r{};
        r.m[0][0] = r.m[1][1] = r.m[2][2] = 1.0f;
        return r;
    }

    // Rotation matrices (angles in radians)
    static Mat3 rotX(float a) {
        float c = cosf(a), s = sinf(a);
        Mat3 r{};
        r.m[0][0]=1;  r.m[1][1]=c; r.m[1][2]=-s;
                      r.m[2][1]=s; r.m[2][2]= c;
        return r;
    }

    static Mat3 rotY(float a) {
        float c = cosf(a), s = sinf(a);
        Mat3 r{};
        r.m[0][0]= c; r.m[0][2]=s;
        r.m[1][1]= 1;
        r.m[2][0]=-s; r.m[2][2]=c;
        return r;
    }

    static Mat3 rotZ(float a) {
        float c = cosf(a), s = sinf(a);
        Mat3 r{};
        r.m[0][0]=c; r.m[0][1]=-s;
        r.m[1][0]=s; r.m[1][1]= c;
        r.m[2][2]=1;
        return r;
    }

    // Matrix multiply
    Mat3 operator*(const Mat3& o) const {
        Mat3 r{};
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                for (int k = 0; k < 3; k++)
                    r.m[i][j] += m[i][k] * o.m[k][j];
        return r;
    }

    // Transform a vector
    Vec3 operator*(const Vec3& v) const {
        return {
            m[0][0]*v.x + m[0][1]*v.y + m[0][2]*v.z,
            m[1][0]*v.x + m[1][1]*v.y + m[1][2]*v.z,
            m[2][0]*v.x + m[2][1]*v.y + m[2][2]*v.z
        };
    }

    static Mat3 fromEuler(float roll, float pitch, float yaw) {
        return rotZ(yaw) * rotY(pitch) * rotX(roll);
    }
};
