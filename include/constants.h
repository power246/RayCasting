#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <cmath>
#include <limits>

namespace Math
{
    constexpr float PI = 3.14159265358979323846f;    // perdefined PI
    constexpr float INV_PI = 0.31830988618379067154; // perdefined inverse of PI
    constexpr float E = 2.71828182845904523536f;     // perdefined E

    // degree convert to radians
    inline float degreeToRadians(float degree) {
        return degree * PI / 180.0f;
    }

    // floating point number comparison accuracy
    constexpr float EPSILON = 0.001f;

    // infinity
    constexpr float INF = std::numeric_limits<float>::infinity();

} // namespace Math


#endif