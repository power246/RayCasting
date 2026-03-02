#ifndef CONE_H
#define CONE_H

#include "objects.h"
#include "vector3.h"

class Cone : public Object {
public:
    Point3 center;
    float theta, height; // theta in degree
    Vector3 axisDir;

    // apex point c, angle th, height h, axis direction axisDir, material color m
    Cone(Point3 c, float th, float h, Vector3 dir, const Material& m);

    // inherit from Object
    bool intersect(const Ray& ray, HitRecord& rec) override;
};


#endif