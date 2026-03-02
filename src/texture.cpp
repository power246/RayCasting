#include "texture.h"
#include <fstream>
#include <sstream>
#include <iostream>


void Texture::load(const std::string& filename) {
    std::string fullPath = "texture/" + filename;
    std::ifstream file(fullPath);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open texture file: " << fullPath << std::endl;
        exit(1);
    }

    std::string header;
    file >> header;
    if (header != "P3") {
        std::cerr << "Error: Texture " << fullPath << " is not in P3 format." << std::endl;
        exit(1);
    }

    // helper to skip comments in PPM
    auto skipComments = [](std::ifstream& f) {
        std::string line;
        while (f >> std::ws && f.peek() == '#') {
            std::getline(f, line);
        }
    };

    int maxColor;
    skipComments(file); file >> width;
    skipComments(file); file >> height;
    skipComments(file); file >> maxColor;

    pixels.clear();
    pixels.reserve(width * height);

    float r, g, b;
    float scale = 1.0f / static_cast<float>(maxColor);

    while (file >> r >> g >> b) {
        pixels.push_back(Color(r * scale, g * scale, b * scale));
    }

    if (pixels.size() != static_cast<size_t>(width * height)) {
        std::cerr << "Error: Pixel count mismatch in texture: " << fullPath << std::endl;
        exit(1);
    }

}

Color Texture::sample(float u, float v) const {
    if (pixels.empty()) return Color(0, 0, 0);

    u = u - std::floor(u);
    v = v - std::floor(v);

    // Map u, v to i (0 to width-1), j (0 to height-1)
    int i = static_cast<int>(u * (width - 1));
    int j = static_cast<int>(v * (height - 1));

    return pixels[j * width + i];
}

