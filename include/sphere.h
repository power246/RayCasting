#ifndef SPHERE_H
#define SPHERE_H

#include "objects.h"
#include "vector3.h"

class Sphere : public Object {
public:
    Point3 center;
    float radius;

    // center c, radius r, material color m
    Sphere(Point3 c, float r, const Material& m, int tID = -1, int nID = -1);

    bool intersect(const Ray& ray, HitRecord& rec) override;
};


#endif