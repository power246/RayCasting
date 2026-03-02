#include "cylinder.h"
#include "constants.h"
#include <cmath>

Cylinder::Cylinder(Point3 c, float r, float h, Vector3 dir, const Material& m) : Object(m), center(c), radius(r), height(h), axisDir(dir) {}

bool Cylinder::intersect(const Ray& ray, HitRecord& rec) {
    Vector3 v = axisDir.normalize();
    Vector3 oc = ray.origin - center;

    // side intersection detection
    float dPerp = ray.direction.dot(v);
    float fPerp = oc.dot(v);

    float a = ray.direction.dot(ray.direction) - dPerp * dPerp;
    float b = 2.0f * (ray.direction.dot(oc) - dPerp * fPerp);
    float c = oc.dot(oc) - (fPerp * fPerp) - (radius * radius);

    float discriminant = b * b - 4 * a * c;
    float tSide = Math::INF;

    if (discriminant >= 0) {
        // two intersection points
        if (std::abs(a) > Math::EPSILON) {
            float sqrtD = std::sqrt(discriminant);
            float t0 = (-b - sqrtD) / (2.0f * a);
            float t1 = (-b + sqrtD) / (2.0f * a);

            for (float t : {t0, t1}) {
                if (t > Math::EPSILON && t < rec.t) {
                    Point3 x = ray.pointAt(t);
                    float projection = (x - center).dot(v);
                    if (projection >= 0 && projection <= height) {
                        tSide = t;
                        break;
                    }
                }
            }
        }
    }

    // upper and lower surface intersection detection
    float tCap = Math::INF;
    // bottom and top
    float denominators = ray.direction.dot(v);

    if (std::abs(denominators) > Math::EPSILON) {
        Point3 centers[] = {center, center + v * height};
        for (Point3 cen : centers) {
            float t = (cen - ray.origin).dot(v) / denominators;
            if (t > Math::EPSILON && t < rec.t) {
                Point3 x = ray.pointAt(t);
                // check if it is in the disk
                if ((x - cen).dot(x - cen) <= radius * radius) {
                    tCap = std::min(tCap, t);
                }
            }
        }
    }


    // final comperation
    float tMin = std::min(tSide, tCap);
    if (tMin < rec.t) {
        rec.t = tMin;
        rec.hit = true;
        rec.p = ray.pointAt(rec.t);
        rec.mtl = this->mtlColor;
        if (tMin == tCap) {
            // If the intersection point is on the bottom face, the normal is -v; if on the top face, the normal is v
            float interaction = (rec.p - center).dot(v);
            Vector3 normal = (interaction < Math::EPSILON) ? (v * -1.0f) : v;
            rec.normal = (ray.direction.dot(normal) < 0) ? normal : normal * -1.0f; // deal with the light inside the object
        }
        else {
            // Side: From the projection point P_axis on the axis, point towards P
            Vector3 cp = rec.p - center;
            Vector3 projection = v * cp.dot(v);
            Vector3 normal = (cp - projection).normalize();
            rec.normal = (ray.direction.dot(normal) < 0) ? normal : normal * -1.0f; // deal with the light inside the object
        }
        return true;
    }
    return false;
}
