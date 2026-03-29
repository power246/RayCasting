#include "ellipsoid.h"
#include "constants.h"
#include <cmath>

Ellipsoid::Ellipsoid(Point3 cnt, float a, float b, float c, const Material& m) : Object(m), center(cnt), xRadius(a), yRadius(b), zRadius(c) {}

bool Ellipsoid::intersect(const Ray& ray, HitRecord& rec) {
    Vector3 oc = ray.origin - center;
    float invA2 = 1.0f / (xRadius * xRadius);
    float invB2 = 1.0f / (yRadius * yRadius);
    float invC2 = 1.0f / (zRadius * zRadius);

    float A = (ray.direction.x * ray.direction.x * invA2) + 
              (ray.direction.y * ray.direction.y * invB2) +
              (ray.direction.z * ray.direction.z * invC2);
    float B = 2.0f * (
                      (oc.x * ray.direction.x * invA2) + 
                      (oc.y * ray.direction.y * invB2) + 
                      (oc.z * ray.direction.z * invC2)
                     );
    float C = (oc.x * oc.x * invA2) + 
              (oc.y * oc.y * invB2) + 
              (oc.z * oc.z * invC2) - 1.0f;
    
    float discriminant = B * B - 4.0f * A * C;

    if (discriminant < 0) return false;

    // two intersection points
    float sqrtD = std::sqrt(discriminant);
    float t0 = (-B - sqrtD) / (2.0f * A);
    float t1 = (-B + sqrtD) / (2.0f * A);

    // get the closest t
    float temp_t = t0;
    if (temp_t < Math::EPSILON) temp_t = t1;

    // update HitRecord
    if (temp_t > Math::EPSILON && temp_t < rec.t) {
        rec.t = temp_t;
        rec.hit = true;
        rec.p = ray.pointAt(rec.t);
        rec.mtl = this->mtlColor;
        rec.textureID = this->texID;
        rec.normalTexID = this->normalTexID;
        Vector3 localP = rec.p - center;
        Vector3 outwardNormal = Vector3(localP.x / (xRadius * xRadius), 
                                       localP.y / (yRadius * yRadius),
                                       localP.z / (zRadius * zRadius)).normalize();
        rec.frontFace = (ray.direction.dot(outwardNormal) < 0);
        rec.normal = rec.frontFace ? outwardNormal : (outwardNormal * -1.0f);
        return true;
    }
    return false;

}