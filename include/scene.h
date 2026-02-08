#ifndef SCENE_H
#define SCENE_H

#include "vector3.h"
#include "color.h"
#include "camera.h"
#include "objects.h"
#include "sphere.h"
#include "cone.h"
#include "cylinder.h"
#include "ellipsoid.h"
#include <memory>
#include <string>
#include <vector>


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

    // objects
    std::vector<std::unique_ptr<Object>> objects;
    Camera camera;
    

    // constructor
    Scene(): vfov(45.0f), isParallel(false), parallelH(0), width(0), height(0) {};
    ~Scene() = default;

    // load and read the file
    bool loadScene(const std::string& filename);

    // generate PPM data
    void render(const std::string& outputName);
    
private:
    
};

#endif // SCENE_H