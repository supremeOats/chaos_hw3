#pragma once

#include <iostream>
#include <fstream>
#include <ctime>
#include <string>
#include <cmath>

struct Color
{
    unsigned char r;
    unsigned char g;
    unsigned char b;

    friend std::ofstream& operator<< (std::ofstream& f, const Color& c)
    {
        f.write((const char*) &c.r, sizeof(char));
        f.write((const char*) &c.g, sizeof(char));
        f.write((const char*) &c.b, sizeof(char));

        return f;
    }
};

struct Point
{
    double x, y;
};

struct Vector3D
{
    double x, y, z;
};

float len(const Vector3D& v)
{
    return std::sqrt(
        v.x*v.x + v.y*v.y + v.z*v.z
    );
}

Vector3D normilize(const Vector3D& v)
{
    float length = len(v);

    return Vector3D {
        v.x / length,
        v.y / length,
        v.z / length
    };
}

// This is my initial solution before I realized I had misunderstood the problem.
// The coordinates are not converted to NDC so the resulting image is different depending on the
// resulution.
void generate_norm_vector_map(const int height, const int width, const int maxColorComponent)
{
    std::string fName = "image_" + std::to_string(std::time(nullptr)) + ".ppm";
    std::ofstream ppmImage(fName, std::ios::binary | std::ios::trunc);

    ppmImage << "P6" << '\n';
    ppmImage << width << ' ' << height << '\n';
    ppmImage << maxColorComponent << '\n';

    if (ppmImage.is_open()) {
        for (size_t row = 0; row < height; ++row) {
            for (size_t col = 0; col < width; ++col) {                
                Point pCenter {col + 0.5, row + 0.5};
                
                Point screenCoord {
                    pCenter.x - (height / 2),
                    pCenter.y - (width / 2)
                };

                Vector3D vec {
                    screenCoord.x,
                    screenCoord.y,
                    -1
                };
                vec = normilize(vec);
            
                Color currColor {
                    (unsigned char) (std::abs(vec.x) * 255),
                    (unsigned char) (std::abs(vec.y) * 255),
                    (unsigned char) (std::abs(vec.z) * 255)
                };

                ppmImage << currColor;
            }
            
        }
        
        ppmImage.close();
    }

}