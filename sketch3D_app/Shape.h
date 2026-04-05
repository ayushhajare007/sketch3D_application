#pragma once


enum class ShapeType {Square, Rectangle, Circle};
enum class AppState { DrawSquare, DrawRectangle, DrawCircle, Scale};

struct Shape {
	ShapeType type;
	float x, y;
	float width, height;
	bool selected = false;
	bool is3D = false;
};
struct Vertex { 
	float x, y, z, r, g, b; 
};
