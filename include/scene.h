#ifndef SCENE_H
#define SCENE_H

#include "vector3.h"
#include "vector2.h"
#include "color.h"
#include "camera.h"
#include "objects.h"
#include "light.h"
#include "sphere.h"
#include "cone.h"
#include "cylinder.h"
#include "ellipsoid.h"
#include "texture.h"
#include "triangle.h"
#include <memory>
#include <string>
#include <vector>


struct DepthCue
{
    bool enabled = false;
    Color color;               // dcr, dcg, dcb
    float alphaMin, alphaMax;  // min, max
    float distMin, distMax;    // distmin, distmax
};


class Scene {
public:
    // camera parameters
    Point3 eye;
    Vector3 viewdir, updir;
    float vfov;
    bool isParallel;
    float parallelH;

    // image
    int width, height;

    // coloers
    Color bgColor;
    Color mltColor;

    // textures
    std::vector<std::shared_ptr<Texture>> textureList;
    std::vector<std::shared_ptr<Texture>> normalMapList;
    int currentTexID = -1;
    int currentNormalTexID = -1;

    // objects
    std::vector<std::unique_ptr<Object>> objects;

    // Global pools for OBJ-style indexing
    std::vector<Point3> vertices;
    std::vector<Vector2> texCoords;
    std::vector<Vector3> normals;

    // lights
    std::vector<Light> lights;
    DepthCue dc;

    Camera camera;
    

    // constructor
    Scene(): vfov(45.0f), isParallel(false), parallelH(0), width(0), height(0) {};
    ~Scene() = default;

    // load and read the file
    bool loadScene(const std::string& filename);

    // culculate all the lights
    Color shadeRay(const Ray& ray, const HitRecord& rec);

    // generate PPM data
    void render(const std::string& outputName);
    
private:
    // Helper to parse face tokens like "v", "v/vt", "v//vn", or "v/vt/vn"
    void parseFaceToken(const std::string& token, int& v, int& vt, int& vn);
    
};

#endif // SCENE_H