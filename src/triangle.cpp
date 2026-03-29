#include "triangle.h"
#include "constants.h"


Triangle::Triangle(int v[3], int vt[3], int vn[3],
                    const std::vector<Point3>& pV,
                    const std::vector<Vector2>& pVT,
                    const std::vector<Vector3>& pVN,
                    const Material& m, int tID, int nID)
    : Object(m, tID, nID), poolV(pV), poolVT(pVT), poolVN(pVN) {
    for (int i = 0; i < 3; i++) {
        vIdx[i] = v[i];
        vtIdx[i] = vt[i];
        vnIdx[i] = vn[i];
    }
}


bool Triangle::intersect(const Ray& ray, HitRecord& rec) {
    // Get vertex position from the pool
    const Point3& p0 = poolV[vIdx[0]];
    const Point3& p1 = poolV[vIdx[1]];
    const Point3& p2 = poolV[vIdx[2]];

    // Edge vectors
    Vector3 edge1 = p1 - p0;
    Vector3 edge2 = p2 - p0;

    // Calculate determinant: helps determine if ray is parallel to triangle
    Vector3 pvec = ray.direction.cross(edge2);
    float det = edge1.dot(pvec);

    // If determinant is near zero, ray lies in plane of triangle or is parallel
    if (std::abs(det) < Math::EPSILON) return false;
    float invDet = 1.0f / det;

    // Calculate distance from p0 to ray origin
    Vector3 tvec = ray.origin - p0;

    // Calculate u parameter and test bound
    float u = tvec.dot(pvec) * invDet;
    if (u < 0.0f || u > 1.0f) return false;

    // Calculate v parameter and test bound
    Vector3 qvec = tvec.cross(edge1);
    float v = ray.direction.dot(qvec) * invDet;
    if (v < 0.0f || v + u > 1.0f) return false;

    // t, the distance along the ray to the intersection
    float t = edge2.dot(qvec) * invDet;

    if (t > Math::EPSILON && t < rec.t) {
        rec.t = t;
        rec.hit = true;
        rec.p = ray.pointAt(t);
        rec.mtl = this->mtlColor;
        rec.textureID = this->texID;
        rec.normalTexID = this->normalTexID;

        // edge vectors
        Vector3 e1 = p1 - p0;
        Vector3 e2 = p2 - p0;

        // Barycentric weights for interpolation
        float w = 1.0f - u - v;

        // frontFace is determined by the geometric face normal
        Vector3 faceNormal = edge1.cross(edge2).normalize();
        rec.frontFace = (ray.direction.dot(faceNormal) < 0);

        // Smooth shading
        if (vnIdx[0] != -1 && vnIdx[1] != -1 && vnIdx[2] != -1) {
            Vector3 smoothNormal = poolVN[vnIdx[0]] * w + 
                                   poolVN[vnIdx[1]] * u + 
                                   poolVN[vnIdx[2]] * v;
            rec.normal = smoothNormal.normalize();
        }
        else {
            // geometric face normal
            rec.normal = edge1.cross(edge2).normalize();
        }

        // Ensure normal faces towards the ray origin
        if (ray.direction.dot(rec.normal) > 0) {
            rec.normal = rec.normal * -1.0f;
        }

        // compute Tangent and Bitangent
        if (vtIdx[0] != -1 && vtIdx[1] != -1 && vtIdx[2] != -1) {
            // Texture coordinate interpolation
            rec.uv = poolVT[vtIdx[0]] * w +
                     poolVT[vtIdx[1]] * u +
                     poolVT[vtIdx[2]] * v;

            // Compute tangent/bitangent from UV deltas
            float du1 = poolVT[vtIdx[1]].x - poolVT[vtIdx[0]].x;
            float dv1 = poolVT[vtIdx[1]].y - poolVT[vtIdx[0]].y;
            float du2 = poolVT[vtIdx[2]].x - poolVT[vtIdx[0]].x;
            float dv2 = poolVT[vtIdx[2]].y - poolVT[vtIdx[0]].y;

            float denom = du1 * dv2 - du2 * dv1;
            if (std::abs(denom) > Math::EPSILON) {
                float f = 1.0f / denom;
                rec.tangent = ((e1 * dv2 - e2 * dv1) * f).normalize();
                rec.bitangent = ((e2 * du1 - e1 * du2) * f * -1.0f).normalize();
            }
            else {
                // fall back to edge-based tangent
                rec.tangent = e1.normalize();
                rec.bitangent = rec.normal.cross(rec.tangent).normalize();
            }

        }
        else {
            // No texture coordinates, build an arbitrary tangent frame
            rec.tangent = e1.normalize();
            rec.bitangent = rec.normal.cross(rec.tangent).normalize();
        }

        return true;
    }

    return false;
}