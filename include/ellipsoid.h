#ifndef ELLIPSOID_H
#define ELLIPSOID_H

#include "objects.h"
#include "vector3.h"

class Ellipsoid : public Object {
public:
    Point3 center;
    float xRadius, yRadius, zRadius;

    // center cnt, x-axis radius a, y-axis radius b, z-axis radius c, material color m
    Ellipsoid(Point3 cnt, float a, float b, float c, const Material& m);

    bool intersect(const Ray& ray, HitRecord& rec) override;
};


#endif