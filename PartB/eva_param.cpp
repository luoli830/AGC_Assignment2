#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <cmath>

struct Vector3 {
    float x, y, z;
};

// Computes the cross product of two vectors
Vector3 cross(Vector3 a, Vector3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
int main() {

    std::string filename = "flat_surface.obj";
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Could not open " << filename << std::endl;
        return 1;
    }

    std::vector<Vector3> vertices;
    double sumSqSlope = 0.0;
    int triangleCount = 0;
    std::string line;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string type;
        ss >> type;

        if (type == "v") {
            float x, y, z;
            ss >> x >> y >> z;
            vertices.push_back({x, y, z});
        } else if (type == "f") {
            int i1, i2, i3;
            // Basic OBJ parser (assumes simple 'f v1 v2 v3' format)
            ss >> i1 >> i2 >> i3;
            
            // OBJ is 1-indexed
            Vector3 v0 = vertices[i1 - 1];
            Vector3 v1 = vertices[i2 - 1];
            Vector3 v2 = vertices[i3 - 1];

            // 1. Calculate Face Normal
            Vector3 edge1 = {v1.x - v0.x, v1.y - v0.y, v1.z - v0.z};
            Vector3 edge2 = {v2.x - v0.x, v2.y - v0.y, v2.z - v0.z};
            Vector3 n = cross(edge1, edge2);
            
            float len = std::sqrt(n.x*n.x + n.y*n.y + n.z*n.z);
            float nz = std::abs(n.z / len); // cos(theta)

            // 2. Beckmann alpha is the RMS of tan(theta)
            // tan^2(theta) = (1 - cos^2(theta)) / cos^2(theta)
            if (nz > 0.0001f) {
                float tanSqTheta = (1.0f - nz * nz) / (nz * nz);
                sumSqSlope += tanSqTheta;
                triangleCount++;
            }
        }
    }

    float alpha = std::sqrt(sumSqSlope / triangleCount);
    std::cout << "Analysis of " << filename << ":" << std::endl;
    std::cout << "Calculated Beckmann Alpha: " << alpha << std::endl;

    return 0;
}
