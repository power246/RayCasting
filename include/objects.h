#ifndef OBJECTS_H
#define OBJECTS_H

#include "vector3.h"
#include "vector2.h"
#include "color.h"
#include "ray.h"
#include "constants.h"
#include <cmath>


struct Material {
    Color diffuseColor;  // Od (Odr, Odg, Odb)
    Color specularColor; // Os (Osr, Osg, Osb)
    float ka;            // ambient light coefficient
    float kd;            // diffuse reflection coefficient
    float ks;            // specular reflection coefficient
    float n;             // shininess
    float alpha;         // opacity
    float eta;           // refraction

    // default constructor
    Material() : diffuseColor(0, 0, 0), specularColor(0, 0, 0), ka(0), kd(0), ks(0), n(1) {}
};

// store the closest hit point
struct HitRecord {
    float t;
    bool hit;
    Material mtl;
    Point3 p;
    Vector3 normal;
    Vector3 tangent;
    Vector3 bitangent;

    Point2 uv;          // Texture coordinates at the hit point
    int textureID;      // Index of the texture in the scene (-1 if untextured)
    int normalTexID;    // Index of the normal texture in the scene (-1 if untextured)
    bool frontFace;     // true if the ray hits from outside (outer surface)

    // default constructor
    HitRecord() : t(Math::INF), hit(false), uv(0,0), textureID(-1), normalTexID(-1), frontFace(true) {}
};


// abstruct class for all the objects
class Object {
public:
    Material mtlColor;
    int texID;
    int normalTexID;

    Object(const Material& m, int tID = -1, int nID = -1) : mtlColor(m), texID(tID), normalTexID(nID) {}
    virtual ~Object() = default;

    // calculate the interaction between ray and the object
    virtual bool intersect(const Ray& ray, HitRecord& rec) = 0;

};

#endif // OBJECTS_H