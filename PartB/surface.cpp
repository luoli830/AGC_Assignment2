#include <iostream>
#include <vector>
#include <random>
#include <fstream>

void generateRoughObj(const std::string& filename, float length, float width, int resX, int resY, float roughness) {
    std::ofstream outFile(filename);
    if (!outFile.is_open()) return;

    std::default_random_engine generator;
    std::uniform_real_distribution<float> distribution(-roughness, roughness);

    // 1. Write Vertices (v x y z)
    for (int j = 0; j <= resY; ++j) {
        for (int i = 0; i <= resX; ++i) {
            float x = (float)i / resX * length - length / 2.0f;
            float y = (float)j / resY * width - width / 2.0f;
            float z = distribution(generator);
            outFile << "v " << x << " " << y << " " << z << "\n";
        }
    }

    // 2. Write Faces (f v1 v2 v3) - Note: OBJ is 1-indexed
    for (int j = 0; j < resY; ++j) {
        for (int i = 0; i < resX; ++i) {
            // Calculate 1-based vertex indices
            int v0 = j * (resX + 1) + i + 1;
            int v1 = v0 + 1;
            int v2 = (j + 1) * (resX + 1) + i + 1;
            int v3 = v2 + 1;

            // Two triangles per grid cell
            outFile << "f " << v0 << " " << v1 << " " << v2 << "\n";
            outFile << "f " << v1 << " " << v3 << " " << v2 << "\n";
        }
    }

    outFile.close();
    std::cout << "Successfully generated " << filename << std::endl;
}

int main() {
    // Parameters: filename, length, width, resX, resY, roughness
    generateRoughObj("flat_surface.obj", 10.0f, 10.0f, 1000, 1000, 0.0f);
    return 0;
}
