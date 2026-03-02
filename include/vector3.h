#ifndef VECTOR3_H
#define VECTOR3_H

#include "constants.h"
#include <iostream>
#include <cmath>
#include <stdexcept>

class Vector3 {
public:
    float x, y, z;

    // constuctors
    Vector3() : x(0), y(0), z(0) {}
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}

    // copy constructor
    Vector3(const Vector3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }

    // assignment operator
    Vector3& operator=(const Vector3& other) {
        if (this != &other) {
            x = other.x;
            y = other.y;
            z = other.z;
        }
        return *this;
    }

    Vector3 operator+(const Vector3& v) const { return Vector3(x+v.x, y+v.y, z+v.z); }; // Vector plus
    Vector3 operator-(const Vector3& v) const { return Vector3(x-v.x, y-v.y, z-v.z); }; // Vector minus
    Vector3 operator*(float s) const { return Vector3(x*s, y*s, z*s); }; // scaler mult.
    Vector3 operator/(float s) const { return Vector3(x/s, y/s, z/s); }; // scaler div.

    // dot product
    float dot(const Vector3& v) const {
        return x*v.x + y*v.y + z*v.z;
    }

    // cross product
    Vector3 cross(const Vector3& v) const {
        return Vector3(y*v.z - z*v.y,
                       z*v.x - x*v.z,
                       x*v.y - y*v.x);
    }

    // vector length
    float length() const {
        return std::sqrt(x*x + y*y + z*z);
    }

    // normalize the vector
    Vector3 normalize() const{
        float len = length();
        if (len < Math::EPSILON) {
            throw std::runtime_error("Cannot normalize zero-length vector.");
        }
        return *this / len;
    }

    ~Vector3() = default;
    
private:
    
};

using Point3 = Vector3;

#endif // VECTOR3_H