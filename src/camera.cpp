#include "camera.h"
#include "constants.h"
#include <cmath>



void Camera::setupPerspective(Point3 eye, Vector3 viewdir, Vector3 updir, 
                              float vfov, int width, int height) {

    this->eye = eye;
    this->isParallel = false;

    // calculate the view height and width
    float theta = Math::degreeToRadians(vfov);
    float hViewport = 2.0f * std::tan(theta / 2.0f) * viewportDis;
    float aspectRatio = (float)width / (float)height;
    float wViewport = hViewport * aspectRatio;

    // build camera coordinate system
    w = viewdir.normalize() * -1.0f;   // look at -w direction
    u = updir.cross(w).normalize();    // right direction of camera
    v = w.cross(u);                    // up direction of camera

    // calculate the viewport vectors
    Vector3 viewportU = u * wViewport;  // width of the viewport
    Vector3 viewportV = v * hViewport;  // height of the viewport

    // calculate the pixel spacing vectors
    deltaU = viewportU / (float)width;  // horizontal displacement of one pixel (right direction)
    deltaV = viewportV / (float)height; // vertical displacement of one pixel (up direction)

    // calculate the upper left pixel
    upperLeftCorner = eye - (w * viewportDis) - (viewportU * 0.5f) + (viewportV * 0.5f)
                      + (deltaU * 0.5f) - (deltaV * 0.5f);

}


void Camera::setupParallel(Point3 eye, Vector3 viewdir, Vector3 updir, 
                           float parallelH, int width, int height) {

    this->eye = eye;
    this->isParallel = true;
    this->parallelHeight = parallelH;

    // calculate the view height and width
    float aspectRatio = (float)width / (float)height;
    float wViewport = parallelHeight * aspectRatio;

    // build camera coordinate system
    w = viewdir.normalize() * -1.0f;   // look at -w direction
    u = updir.cross(w).normalize();    // right direction of camera
    v = w.cross(u);                    // up direction of camera

    // calculate the viewport vectors
    Vector3 viewportU = u * wViewport;  // width of the viewport
    Vector3 viewportV = v * parallelHeight;  // height of the viewport

    // calculate the pixel spacing vectors
    deltaU = viewportU / (float)width;  // horizontal displacement of one pixel (right direction)
    deltaV = viewportV / (float)height; // vertical displacement of one pixel (up direction)

    // calculate the upper left pixel
    upperLeftCorner = eye - (viewportU * 0.5f) + (viewportV * 0.5f)
                      + (deltaU * 0.5f) - (deltaV * 0.5f);

}


Ray Camera::getRay(int i, int j) const {
    // i is column (x), j is row (y)
    if (isParallel) {
        Point3 rayOrigin = upperLeftCorner + (deltaU * (float)i) - (deltaV * (float)j);
        return Ray(rayOrigin, w * -1.0f);
    } else {
        Point3 pixelPoint = upperLeftCorner + (deltaU * (float)i) - (deltaV * (float)j);
        return Ray(eye, (pixelPoint - eye).normalize());
    }
}
