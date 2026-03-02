#ifndef TEXTURE_H
#define TEXTURE_H

#include <vector>
#include <string>
#include "color.h"

class Texture {
public:
    int width, height;
    std::vector<Color> pixels;

    Texture() : width(0), height(0) {}
    
    // Function to load P3 PPM from the "textures/" folder
    void load(const std::string& filename);

    // Retrieve color at (u, v) using nearest neighbor
    Color sample(float u, float v) const;
};

#endif