#include "sphere.h"
#include "constants.h"
#include <cmath>

Sphere::Sphere(Point3 c, float r, Color col) : Object(col), center(c), radius(r) {}

bool Sphere::intersect(const Ray& ray, HitRecord& rec) {
    Vector3 oc = ray.origin - center;
    float a = ray.direction.dot(ray.direction);
    float b = 2.0f * oc.dot(ray.direction);
    float c = oc.dot(oc) - radius * radius;
    float discriminant = b * b - 4.0f * a * c;

    if (discriminant < 0) return false;

    // two intersection points
    float sqrtD = std::sqrt(discriminant);
    float t0 = (-b - sqrtD) / (2.0f * a);
    float t1 = (-b + sqrtD) / (2.0f * a);

    // get the closest t
    float temp_t = t0;
    if (temp_t < Math::EPSILON) temp_t = t1;

    // update HitRecord
    if (temp_t > Math::EPSILON && temp_t < rec.t) {
        rec.t = temp_t;
        rec.hit = true;
        rec.p = ray.pointAt(rec.t);
        rec.color = this->mtlColor;
        return true;
    }
    return false;

}
