#include <fstream>
#include <stdlib.h>
#include "utils.h"

static const int imageWidth = 300;
static const int imageHeight = 1200;
static const int maxColorComponent = 255;

int main()
{
    // generate_norm_vector_map(imageHeight, imageWidth, maxColorComponent);

    std::string fName = "image_" + std::to_string(std::time(nullptr)) + ".ppm";
    std::ofstream ppmImage(fName, std::ios::binary | std::ios::trunc);

    ppmImage << "P6" << '\n';
    ppmImage << imageWidth << ' ' << imageHeight << '\n';
    ppmImage << maxColorComponent << '\n';

    if (ppmImage.is_open()) {
        for (size_t row = 0; row < imageHeight; ++row) {
            for (size_t col = 0; col < imageWidth; ++col) {                
                
                // Center of the pixel is offset from the top left corner by 0.5 on both axes
                Point pCenter {col + 0.5, row + 0.5};
                
                pCenter.x /= imageWidth;
                pCenter.y /= imageHeight;

                // We offset the coordinate system such that its center lies on the Z axis
                Point screenCoord {
                    pCenter.x - 0.5,
                    pCenter.y - 0.5
                };

                //
                Vector3D vec {
                    screenCoord.x,
                    screenCoord.y,
                    -1
                };

                vec = normilize(vec);

                // At calculation of the color we take the absolute values of the vector's elements
                // this way the color is detriment based on how much the vector "deviates" from the
                // Z axis.
                Color currColor {
                    (unsigned char) (std::abs(vec.x) * 255),
                    (unsigned char) (std::abs(vec.y) * 255),
                    (unsigned char) (std::abs(vec.z) * 255)
                };

                // NB
                // If we pass the negative values as they are, the unsigned char will "overflow"
                // as the representations of -1 and 255, -2 and 254, so on, are the same.
                // This results in a harsh seperation of the image between its axes, coresponding
                // to the X and Y axes of the space coordinate system, as seen in
                // image_negaitve_vals.ppm.

                ppmImage << currColor;
            }
            
        }
        
        ppmImage.close();
    }

    return 0;
}
