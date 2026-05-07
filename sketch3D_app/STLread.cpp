#include "STLread.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include<string>
#include<vector>
#include <map>
#include <tuple>
#include <cmath>

std::vector<Vertex> STLread::load(const std::string& filename) {

    std::vector<Vertex> mesh;

    std::ifstream file(filename);
    if (!file) {
        std::cout << "file not found\n";
        return mesh;
    }

    // optimized data structure
    std::vector<Vertex> vertices;  // unique vertices
    std::vector<unsigned int> indices;
    std::map<std::tuple<float, float, float, float, float, float>, unsigned int> indexMap;
    std::vector<float> faceVertices;

    std::string line;

    float nx, ny, nz;
    float r = 1.0f, g = 1.0f, b = 1.0f;

    auto roundKey = [](float v, int decimals = 4) {
        float factor = std::pow(10.0f, decimals);
        return std::round(v * factor) / factor;
        };

    while (std::getline(file, line)) {

        std::stringstream sStream(line);

        std::string word;

        sStream >> word;

        if (word == "facet") {
            sStream >> word;
            sStream >> nx >> ny >> nz;

            // add colour based on the face data of triangles.
            if (nz == 1) {          // front
                r = 1; g = 0; b = 0;
            }
            else if (ny == 1) {     // top
                r = 0; g = 1; b = 0;
            }
            else if (ny == -1) {    // bottom
                r = 0; g = 0; b = 1;
            }
            else if (nz == -1) {    // back
                r = 1; g = 1; b = 0;
            }
            else if (nx == -1) {    // left
                r = 0; g = 1; b = 1;
            }
            else if (nx == 1) {     // right
                r = 1; g = 0; b = 1;
            }
        }
        // Read vertex
        else if (word == "vertex") {
            float x, y, z;
            sStream >> x >> y >> z;

            faceVertices.push_back(x);
            faceVertices.push_back(y);
            faceVertices.push_back(z);

            // When one triangle is collected
            if (faceVertices.size() == 9) {

                std::vector<unsigned int> triIndices;

                for (int i = 0; i < 9; i += 3) {

                    float vx = roundKey(faceVertices[i]);
                    float vy = roundKey(faceVertices[i + 1]);
                    float vz = roundKey(faceVertices[i + 2]);

                    auto key = std::make_tuple(vx, vy, vz,r,g,b);
                    auto it = indexMap.find(key);

                    if (it == indexMap.end()) {
                        unsigned int newIndex = vertices.size();
                        indexMap[key] = newIndex;

                        vertices.push_back({ vx, vy, vz, r, g, b });
                        triIndices.push_back(newIndex);
                    }
                    else {
                        triIndices.push_back(it->second);
                    }
                }

                // store indices
                indices.push_back(triIndices[0]);
                indices.push_back(triIndices[1]);
                indices.push_back(triIndices[2]);

                faceVertices.clear();
            }
        }
    }

    // writing mesh vector to return
    for (unsigned int idx : indices) {
        mesh.push_back(vertices[idx]);
    }

    return mesh;
}