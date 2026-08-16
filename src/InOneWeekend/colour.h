#ifndef COLOUR_H
#define COLOUR_H

#include "vec3.h"

#include <iostream>

using colour = vec3;

void write_colour(std::ostream& out, const colour& pixel_colour) {
    auto r = pixel_colour.x();
    auto g = pixel_colour.y();
    auto b = pixel_colour.z();

    // our internal values are in [0, 1]
    // need to scale these to [0, 255]

    // Q: why use 255.999 to scale instead of 255?
    // A: because of tiny inaccuracies in floating-point math, r = 1.0 might be calculated as r = 0.99999
    //    then 0.99999 * 255 = 254.99999, and int() truncates to 254 -> not perfectly white anymore!
    int rbyte = int(255.999 * r);
    int gbyte = int(255.999 * g);
    int bbyte = int(255.999 * b);

    out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}

#endif