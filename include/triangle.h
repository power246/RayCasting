#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "objects.h"
#include <vector>

class Triangle : public Object {
public:
    int vIdx[3];
    int vtIdx[3];
    int vnIdx[3];

    const std::vector<Point3>& poolV;
    const std::vector<Vector2>& poolVT;
    const std::vector<Vector3>& poolVN;

    Triangle(int v[3], int vt[3], int vn[3],
             const std::vector<Point3>& pV,
             const std::vector<Vector2>& pVT,
             const std::vector<Vector3>& pVN,
             const Material& m, int tID = -1, int nID = -1);

    bool intersect(const Ray& ray, HitRecord& rec) override;
};




#endif // TRIANGLE_H