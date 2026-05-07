#pragma once
#include <vector>
#include <string>

enum class ShapeType {Square, Rectangle, Circle};
enum class AppState { DrawSquare, DrawRectangle, DrawCircle, Scale};

struct Vertex { 
	float x, y, z, r, g, b; 
};

struct Shape {
	ShapeType type;
	float x, y;
	float width, height;

	bool selected = false;

	bool is3D = false;

	std::vector<Vertex> mesh;
	std::string fileName;
};
