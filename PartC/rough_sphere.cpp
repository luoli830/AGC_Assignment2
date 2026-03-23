
#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <random>

struct Point3D { float x, y, z; };

void generateRoughSphere(const std::string& filename, float radius, int longitudes, int latitudes, float max_displacement) {
    std::ofstream outFile(filename);
    
    std::default_random_engine generator(std::random_device{}());
    std::uniform_real_distribution<float> distribution(-max_displacement, max_displacement);

    // 1. Generate Vertices using Latitude/Longitude coordinates
    for (int lat = 0; lat <= latitudes; ++lat) {
        // Vertical angle (from North Pole +PI/2 to South Pole -PI/2)
        float phi = M_PI / 2.0f - (float)lat * M_PI / latitudes; 
        
        for (int lon = 0; lon <= longitudes; ++lon) {
            // Horizontal angle (around the equator 0 to 2*PI)
            float theta = (float)lon * 2.0f * M_PI / longitudes; 
            
            // Calculate the unit normal direction (perfect sphere point)
            float nx = cos(phi) * cos(theta);
            float ny = cos(phi) * sin(theta);
            float nz = sin(phi);

            // Add random 'roughness' along that normal direction
            float current_radius = radius + distribution(generator); 
            
            float x = nx * current_radius;
            float y = ny * current_radius;
            float z = nz * current_radius;

            outFile << "v " << x << " " << y << " " << z << "\n";
        }
    }

    // 2. Connect Vertices into Triangles (Faces)
    for (int lat = 0; lat < latitudes; ++lat) {
        for (int lon = 0; lon < longitudes; ++lon) {
            // Indexing math to find the 4 corners of a grid cell
            int top_left     = lat * (longitudes + 1) + lon + 1;
            int bottom_left  = top_left + longitudes + 1;
            int top_right    = top_left + 1;
            int bottom_right = bottom_left + 1;

            // Create two triangles per quad
            outFile << "f " << top_left << " " << bottom_left << " " << top_right << "\n";
            outFile << "f " << bottom_left << " " << bottom_right << " " << top_right << "\n";
        }
    }
    outFile.close();
}

int main() {
    // 400 longitudes (vertical) and 400 latitudes (horizontal) 
    // creates a very dense mesh for microfacet analysis.
    generateRoughSphere("flat_sphere.obj", 1.0f, 400, 400, 0.0f);
    return 0;
}
