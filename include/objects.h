#ifndef OBJECTS_H
#define OBJECTS_H

#include "vector3.h"
#include "color.h"
#include "ray.h"
#include "constants.h"
#include <cmath>

// store the closest hit point
struct HitRecord {
    float t;
    bool hit;
    Color color;
    Point3 p;

    // default constructor
    HitRecord(Color bgColor) : t(Math::INF), hit(false), color(bgColor) {}
};

// abstruct class for all the objects
class Object {
public:
    Color mtlColor;
    Object(Color c) : mtlColor(c) {}
    virtual ~Object() = default;

    // calculate the interaction between ray and the object
    virtual bool intersect(const Ray& ray, HitRecord& rec) = 0;

};

#endif // OBJECTS_H