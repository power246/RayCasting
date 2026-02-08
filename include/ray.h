#ifndef RAY_H
#define RAY_H

#include "vector3.h"

class Ray {
public:
    Point3 origin;     // starting point
    Vector3 direction; // direction (normalized)

    // constructors
    Ray() : origin(0, 0, 0), direction(0, 0, 1){}
    Ray(const Point3& o, const Vector3& d) : origin(o), direction(d) {}

    // calculate the point on the ray with a distance of t
    Vector3 pointAt(float t) const {
        return origin + (direction * t);
    }

};

#endif