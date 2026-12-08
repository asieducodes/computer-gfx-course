#include <iostream>
#include "Vector3D.h"
#include "Image.h"

int main() {
    try {
        // 1. Generate random noise image
        Image noiseImg(256, 256);
        noiseImg.generateRandom();
        noiseImg.savePPM("../output/random_noise.ppm");
        std::cout << "Saved ../output/random_noise.ppm\n";

        // 2. Generate random gradient image
        Image gradImg(256, 256);
        gradImg.generateRandomGradient();
        gradImg.savePPM("../output/random_gradient.ppm");
        std::cout << "Saved ../output/random_gradient.ppm\n";

        // 3. Generate random checkerboard image
        Image checkerImg(256, 256);
        checkerImg.generateRandomCheckerboard(32);
        checkerImg.savePPM("../output/random_checkerboard.ppm");
        std::cout << "Saved ../output/random_checkerboard.ppm\n";

        // 4. Generate random circles image
        Image circlesImg(256, 256);
        circlesImg.generateRandomCircles(30);
        circlesImg.savePPM("../output/random_circles.ppm");
        std::cout << "Saved ../output/random_circles.ppm\n";

    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
