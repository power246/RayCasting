#ifndef LIGHT_H
#define LIGHT_H

#include "vector3.h"
#include "color.h"


class Light {
public:
    Point3 position; 
    float w;         // 1.0 represents a point light source, 0.0 represents a directional light
    Color i;         // intensity

    // Attenuation coefficient (only for attlight)
    float c1, c2, c3;
    bool hasAttenuation;

    Light(Point3 pos, float w_val, Color intens) : position(pos), w(w_val), i(intens), c1(0), c2(0), c3(0), hasAttenuation(false) {}
    Light(Point3 pos, float w_val, Color intens, float _c1, float _c2, float _c3) : position(pos), w(w_val), i(intens), c1(_c1), c2(_c2), c3(_c3), hasAttenuation(true) {}

    float getAttenuation(float distance) const {
        if (!hasAttenuation) return 1.0f;
        return 1.0f / (c1 + c2 * distance + c3 * distance * distance);
    }

};



#endif