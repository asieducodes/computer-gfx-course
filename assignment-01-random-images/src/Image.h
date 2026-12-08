#ifndef IMAGE_H
#define IMAGE_H

#include <iostream>
#include <vector>
#include <cstdint>
#include <stdexcept>
#include <algorithm>
#include <fstream>
#include <random>
#include <string>

struct Pixel {
    uint8_t r;
    uint8_t g;
    uint8_t b;

    Pixel(uint8_t red = 0, uint8_t green = 0, uint8_t blue = 0)
        : r(red), g(green), b(blue) {}
};

class Image {
private:
    int width;
    int height;
    std::vector<Pixel> pixels;

public:
    Image(int w, int h) : width(w), height(h) {
        if (w <= 0 || h <= 0) {
            throw std::invalid_argument("Width and height must be positive integers.");
        }
        pixels.assign(width * height, Pixel(0, 0, 0));
    }

    int getWidth() const { return width; }
    int getHeight() const { return height; }

    void setPixel(int x, int y, const Pixel &color) {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            throw std::out_of_range("Pixel coordinates out of bounds.");
        }
        pixels[y * width + x] = color;
    }

    Pixel getPixel(int x, int y) const {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            throw std::out_of_range("Pixel coordinates out of bounds.");
        }
        return pixels[y * width + x];
    }

    void fill(const Pixel &color) {
        std::fill(pixels.begin(), pixels.end(), color);
    }

    // 1. Generates pure random RGB noise
    void generateRandom() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dist(0, 255);

        for (auto &pixel : pixels) {
            pixel.r = static_cast<uint8_t>(dist(gen));
            pixel.g = static_cast<uint8_t>(dist(gen));
            pixel.b = static_cast<uint8_t>(dist(gen));
        }
    }

    // 2. Generates a randomized color gradient
    void generateRandomGradient() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dist(0, 255);

        Pixel startColor(dist(gen), dist(gen), dist(gen));
        Pixel endColor(dist(gen), dist(gen), dist(gen));

        for (int y = 0; y < height; ++y) {
            double t = static_cast<double>(y) / (height - 1);
            uint8_t r = static_cast<uint8_t>((1.0 - t) * startColor.r + t * endColor.r);
            uint8_t g = static_cast<uint8_t>((1.0 - t) * startColor.g + t * endColor.g);
            uint8_t b = static_cast<uint8_t>((1.0 - t) * startColor.b + t * endColor.b);

            for (int x = 0; x < width; ++x) {
                setPixel(x, y, Pixel(r, g, b));
            }
        }
    }

    // 3. Generates a checkerboard with two random colors
    void generateRandomCheckerboard(int squareSize = 32) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dist(0, 255);

        Pixel color1(dist(gen), dist(gen), dist(gen));
        Pixel color2(dist(gen), dist(gen), dist(gen));

        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                bool isEven = ((x / squareSize) + (y / squareSize)) % 2 == 0;
                setPixel(x, y, isEven ? color1 : color2);
            }
        }
    }

    // 4. Generates random colored circles on a dark background
    void generateRandomCircles(int circleCount = 25) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> colorDist(0, 255);
        std::uniform_int_distribution<int> xDist(0, width - 1);
        std::uniform_int_distribution<int> yDist(0, height - 1);
        std::uniform_int_distribution<int> rDist(10, std::min(width, height) / 5);

        fill(Pixel(15, 15, 20)); // Dark background

        for (int i = 0; i < circleCount; ++i) {
            int cx = xDist(gen);
            int cy = yDist(gen);
            int radius = rDist(gen);
            Pixel color(colorDist(gen), colorDist(gen), colorDist(gen));

            for (int y = std::max(0, cy - radius); y <= std::min(height - 1, cy + radius); ++y) {
                for (int x = std::max(0, cx - radius); x <= std::min(width - 1, cx + radius); ++x) {
                    int dx = x - cx;
                    int dy = y - cy;
                    if (dx * dx + dy * dy <= radius * radius) {
                        setPixel(x, y, color);
                    }
                }
            }
        }
    }

    // Saves image in binary PPM (P6) format
    void savePPM(const std::string &filename) const {
        std::ofstream file(filename, std::ios::binary);
        if (!file) {
            throw std::runtime_error("Could not open file for writing: " + filename);
        }

        file << "P6\n" << width << " " << height << "\n255\n";
        for (const auto &p : pixels) {
            file.put(p.r);
            file.put(p.g);
            file.put(p.b);
        }
        file.close();
    }

    void displayInfo() const {
        std::cout << "Image Dimensions: " << width << "x" << height << "\n";
    }
};

#endif
