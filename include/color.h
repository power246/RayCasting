#ifndef COLOR_H
#define COLOR_H

#include <algorithm>
#include <cmath>

class Color {
private:
    int r, g, b;

    // setting the boundary
    int within(float v) {
        if (v <= 0.0f) return 0;
        if (v >= 1.0f) return 255;
        return static_cast<int>(std::round(v * 255.0f));
    }

    int within(int v) {
        if (v <= 0) return 0;
        if (v >= 255) return 255;
        return v;
    }

public:
    // constuctors
    Color() : r(0), g(0), b(0) {}
    Color(float r, float g, float b) {
        this->r = within(r);
        this->g = within(g);
        this->b = within(b);
    }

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

    // setters
    void set(float r, float g, float b) {
        this->r = within(r);
        this->g = within(g);
        this->b = within(b);
    }
    void setR(float val) { r = within(val); }
    void setG(float val) { g = within(val); }
    void setB(float val) { b = within(val); }

    // getters
    int getR() const { return r; }
    int getG() const { return g; }
    int getB() const { return b; }

    
    ~Color() = default;

};

#endif // COLOR_H