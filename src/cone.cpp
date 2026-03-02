#include "cone.h"
#include "constants.h"
#include <cmath>

Cone::Cone(Point3 c, float th, float h, Vector3 dir, const Material& m) : Object(m), center(c), theta(th), height(h), axisDir(dir) {}

bool Cone::intersect(const Ray& ray, HitRecord& rec) {
    Vector3 v = axisDir.normalize();
    Vector3 oc = ray.origin - center;
    float cosTheta = std::cos(Math::degreeToRadians(theta));
    float k = cosTheta * cosTheta;
    Point3 bottomCenter = center + v * height;

    // side intersection detection
    float dv = ray.direction.dot(v);
    float ocv = oc.dot(v);

    float a = dv * dv - k * ray.direction.dot(ray.direction);
    float b = 2.0f * (dv * ocv - k * ray.direction.dot(oc));
    float c = ocv * ocv - k * oc.dot(oc);

    float tSide = Math::INF;
    float discriminant = b * b - 4 * a * c;

    if (discriminant >= 0) {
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

    // lower surface intersection detection
    float tCap = Math::INF;
    // bottom
    float denominators = ray.direction.dot(v);

    if (std::abs(denominators) > Math::EPSILON) {
        Point3 cen = center + v * height;
        float t = (cen - ray.origin).dot(v) / denominators;
        if (t > Math::EPSILON && t < rec.t) {
            Point3 x = ray.pointAt(t);
            // check if it is in the disk
            float radius = height * std::tan(Math::degreeToRadians(theta));
            if ((x - cen).dot(x - cen) <= radius * radius) {
                tCap = std::min(tCap, t);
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
            // If the intersection point is on the bottom face, the normal is v
            Vector3 normal = v;
            rec.normal = (ray.direction.dot(normal) < 0) ? normal : normal * -1.0f; // deal with the light inside the object
        }
        else {
            // Side: The projection of the axial vector v in the plane perpendicular to the generatrix e
            Vector3 e = (rec.p - center).normalize();
            Vector3 normal = (e * v.dot(e) - v).normalize();
            rec.normal = (ray.direction.dot(normal) < 0) ? normal : normal * -1.0f; // deal with the light inside the object
        }
        return true;
    }
    return false;
}