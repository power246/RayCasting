#ifndef VECTOR2_H
#define VECTOR2_H

#include "constants.h"
#include <iostream>
#include <cmath>
#include <stdexcept>

class Vector2 {
public:
    float x, y;

    // constuctors
    Vector2() : x(0), y(0) {}
    Vector2(float x, float y) : x(x), y(y) {}

    // copy constructor
    Vector2(const Vector2& other) {
        x = other.x;
        y = other.y;
    }

    // assignment operator
    Vector2& operator=(const Vector2& other) {
        if (this != &other) {
            x = other.x;
            y = other.y;
        }
        return *this;
    }

    Vector2 operator+(const Vector2& v) const { return Vector2(x+v.x, y+v.y); }; // Vector plus
    Vector2 operator-(const Vector2& v) const { return Vector2(x-v.x, y-v.y); }; // Vector minus
    Vector2 operator*(float s) const { return Vector2(x*s, y*s); }; // scaler mult.
    Vector2 operator/(float s) const { return Vector2(x/s, y/s); }; // scaler div.

    // dot product
    float dot(const Vector2& v) const {
        return x*v.x + y*v.y;
    }

    // vector length
    float length() const {
        return std::sqrt(x*x + y*y);
    }

    // normalize the vector
    Vector2 normalize() const{
        float len = length();
        if (len < Math::EPSILON) {
            throw std::runtime_error("Cannot normalize zero-length vector.");
        }
        return *this / len;
    }

    ~Vector2() = default;
    
private:
    
};

using Point2 = Vector2;

#endif // VECTOR2_H