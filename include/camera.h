#ifndef CAMERA_H
#define CAMERA_H

#include "vector3.h"
#include "ray.h"

class Camera {
private:
    Point3 eye;             // eye position
    Vector3 u, v, w;        // camera vextors
    Vector3 deltaU, deltaV; // pixle spacing vector
    Point3 upperLeftCorner;
    bool isParallel;        // is it a parallel projection
    float parallelHeight;   // height when parallel projection

    float viewportDis = 1.0; // the distance between viewport and eye

public:
    Camera() : isParallel(false), parallelHeight(0) {}

    // set up the perspective camera
    void setupPerspective(Point3 eye, Vector3 viewdir, Vector3 updir, 
                          float vfov, int width, int height);

    // set up the parallel camera
    void setupParallel(Point3 eye, Vector3 viewdir, Vector3 updir, 
                       float parallelH, int width, int height);

    // generate the ray depending on the pixel point
    Ray getRay(int i, int j) const;

};


#endif