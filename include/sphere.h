#ifndef SPHERE_H
#define SPHERE_H

#include "objects.h"
#include "vector3.h"

class Sphere : public Object {
public:
    Point3 center;
    float radius;

    // center c, radius r, color col
    Sphere(Point3 c, float r, Color col);

    bool intersect(const Ray& ray, HitRecord& rec) override;
};


#endif