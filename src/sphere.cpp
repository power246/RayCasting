#include "sphere.h"
#include "constants.h"
#include <cmath>

Sphere::Sphere(Point3 c, float r, const Material& m, int tID, int nID) : Object(m, tID, nID), center(c), radius(r) {}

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
        rec.mtl = this->mtlColor;
        rec.normalTexID = this->normalTexID;

        Vector3 outwardNormal = (rec.p - center).normalize();
        rec.frontFace = (ray.direction.dot(outwardNormal) < 0);
        rec.normal = rec.frontFace ? outwardNormal : (outwardNormal * -1.0f);
        
        rec.textureID = this->texID;
        Vector3 localP = (rec.p - center) / radius;  // Get local coordinate on unit sphere

        float phi = std::acos(std::max(-1.0f, std::min(1.0f, localP.z)));  // localP.z = cos(phi)
        rec.uv.y = phi / Math::PI;  // v = phi / pi
        float theta = std::atan2(localP.y, localP.x);  // localP.x = cos(theta)sin(phi), localP.y = sin(theta)sin(phi)
        float rawU = theta / (2.0f * Math::PI);   // u = max(theta/2pi, (theta+2pi)/2pi)
        rec.uv.x = (rawU < 0) ? (rawU + 1.0f) : rawU; // u

        Vector3 tangentRaw(-localP.y, localP.x, 0);
        rec.tangent = (tangentRaw.length() > Math::EPSILON) ? tangentRaw.normalize() : Vector3(1, 0, 0);
        rec.bitangent = rec.normal.cross(rec.tangent).normalize();

        return true;
    }
    return false;

}