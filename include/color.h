#ifndef COLOR_H
#define COLOR_H

#include <algorithm>
#include <cmath>

class Color {
public:
    float r, g, b;

    // constuctors
    Color() : r(0), g(0), b(0) {}
    Color(float r, float g, float b) : r(r), g(g), b(b) {}

    // copy constructor
    Color(const Color& other) {
        r = other.r;
        g = other.g;
        b = other.b;
    }

    // assignment operator
    Color& operator=(const Color& other) {
        if (this != &other) {
            r = other.r;
            g = other.g;
            b = other.b;
        }
        return *this;
    }

    // addition
    Color operator+(const Color& other) const {
        return Color(r + other.r, g + other.g, b + other.b);
    }

    // subtraction
    Color operator-(const Color& other) const {
        return Color(r - other.r, g - other.g, b - other.b);
    }

    // multiplication (with color)
    Color operator*(const Color& other) const {
        return Color(r * other.r, g * other.g, b * other.b);
    }

    // multiplication (with scalar)
    Color operator*(float scalar) const {
        return Color(r * scalar, g * scalar, b * scalar);
    }

    // compound assignment
    Color& operator+=(const Color& other) {
        r += other.r; g += other.g; b += other.b;
        return *this;
    }

    // Limit the color to the range of [0, 1]
    Color clamp() const {
        return Color (
            std::max(0.0f, std::min(1.0f, r)),
            std::max(0.0f, std::min(1.0f, g)),
            std::max(0.0f, std::min(1.0f, b))
        );
    }

    // setters
    void set(float r, float g, float b) {
        this->r = r;
        this->g = g;
        this->b = b;
    }
    void setR(float val) { r = val; }
    void setG(float val) { g = val; }
    void setB(float val) { b = val; }

    // getters
    int getR() const { return r; }
    int getG() const { return g; }
    int getB() const { return b; }


    // The conversion used for the final output of PPM
    int toInt(float value) const {
        return static_cast<int>(std::round(std::max(0.0f, std::min(1.0f, value)) * 255.0f));
    }

    int getIntR() const { return toInt(r); }
    int getIntG() const { return toInt(g); }
    int getIntB() const { return toInt(b); }

    
    ~Color() = default;

};

#endif // COLOR_H