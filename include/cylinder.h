#ifndef CYLINDER_H
#define CYLINDER_H

#include "objects.h"
#include "vector3.h"

class Cylinder : public Object {
public:
    Point3 center;
    float radius, height;
    Vector3 axisDir;

    // bottom center c, radii r, height h, axis direction axisDir, material color m
    Cylinder(Point3 c, float r, float h, Vector3 dir, const Material& m);

    // inherit from Object
    bool intersect(const Ray& ray, HitRecord& rec) override;
};


#endif