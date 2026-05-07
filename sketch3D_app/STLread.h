#pragma once

#include "ShapeRender.h"

#include <vector>
#include <string>

class STLread
{
public:
	static std::vector<Vertex> load(const std::string& filename);


};

//struct triangle {
//    float face[3];
//    float vertex1[3];
//    float vertex2[3];
//    float vertex3[3];
//    float color[3];
//};
//
//std::vector<triangle> triangleReader(const std::string& filename);