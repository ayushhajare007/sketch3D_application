#include "STLwrite.h"

#include <fstream>
#include<string>
#include <cmath>
#include <algorithm>
#include <qmath.h>

using namespace std;

int fileNum;
static int sqNum = 0;
static int reNum = 0;
static int crNum = 0;

struct Vec {
	float x, y, z;
};

Vec subtract(const Vec& a, const Vec& b) {
	return { a.x - b.x, a.y - b.y, a.z - b.z };
}

Vec cross(const Vec& a, const Vec& b) {
	return {
		a.y * b.z - a.z * b.y,
		a.z * b.x - a.x * b.z,
		a.x * b.y - a.y * b.x
	};
}

Vec normalize(const Vec& v) {
	float length = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
	return { v.x / length, v.y / length, v.z / length };
}

Vec normal(Vec v1, Vec v2, Vec v3) {
	Vec n1 = subtract(v2, v1);
	Vec n2 = subtract(v3, v1);
	Vec n3 = cross(n1, n2);

	return normalize(n3);
}

std::string STLwrite::writeQuad(const Shape& s, const std::string& filename){

	float p = s.x;
	float q = s.y;
	float w = s.width;
	float h = s.height;

	string name = (s.type == ShapeType::Square) ? "square" : "rectangle";

	
	string fileName;
	if (!filename.empty()) {
		fileName = filename;   // overwrite existing
	}
	else {
		if (s.type == ShapeType::Square) {
			fileNum = sqNum++;
			fileName = "square" + to_string(fileNum) + ".stl";
		}
		else {
			fileNum = reNum++;
			fileName = "rectangle" + to_string(fileNum) + ".stl";
		}
	}

	ofstream file(fileName);

	file << "solid " << fileName << "\n";

	for (int i = 0; i < 2; i++) {

		Vec v1, v2, v3;
		if (i == 0) {
			v1 = { p, q, 0 };           // top-left
			v2 = { p, q - h, 0 };      // bottom-left
			v3 = { p + w, q, 0 };        // top-right
		}
		else {
			v1 = { p + w, q, 0 };       // top-right
			v2 = { p, q - h, 0 };       // bottom-left
			v3 = { p + w, q - h, 0 };   // bottom-right
		}

		Vec N = normal(v1, v2, v3);

		file << "\tfacet normal " + to_string(N.x) + " " + to_string(N.y) + " " + to_string(N.z) << "\n";
		file << "\t\touter loop" << "\n";
		
		file << "\t\t\tvertex " + to_string(v1.x) + " " + to_string(v1.y) + " " + to_string(v1.z) << "\n";
		file << "\t\t\tvertex " + to_string(v2.x) + " " + to_string(v2.y) + " " + to_string(v2.z) << "\n";
		file << "\t\t\tvertex " + to_string(v3.x) + " " + to_string(v3.y) + " " + to_string(v3.z) << "\n";

		file << "\t\tendloop\n";
		file << "\tendfacet\n";
	
	}
	file << "endsolid " << fileName << "\n";


	return fileName;
}

std::string STLwrite::writeCircle(const Shape& s, const std::string& filename) {
	float p = s.x;
	float q = s.y;
	float ra = s.width;

	string name = "circle";

	string fileName;
	if (!filename.empty()) {
		fileName = filename;   // reuse existing file
	}
	else {
		fileNum = crNum++;
		fileName = name + to_string(fileNum) + ".stl";
	}
	ofstream file(fileName);

	file << "solid " << fileName << "\n";

	int numSlices = 36;
	float step = 2.0f * M_PI / numSlices;
	

	for (int i = 0; i < numSlices; i++) {
		Vec v1, v2, v3;

		float a1 = i * step;
		float a2 = ((i + 1) % numSlices) * step; // ask why % numslices
		v1 = { p, q, 0};
		v2 = { p + ra * cos(a1), q + ra * sin(a1), 0 };
		v3 = { p + ra * cos(a2),q + ra * sin(a2), 0 };

		Vec N = normal(v1, v2, v3);
		
		file << "\tfacet normal " + to_string(N.x) + " " + to_string(N.y) + " " + to_string(N.z) << "\n";
		file << "\t\touter loop" << "\n";

		file << "\t\t\tvertex " + to_string(v1.x) + " " + to_string(v1.y) + " " + to_string(v1.z) << "\n";
		file << "\t\t\tvertex " + to_string(v2.x) + " " + to_string(v2.y) + " " + to_string(v2.z) << "\n";
		file << "\t\t\tvertex " + to_string(v3.x) + " " + to_string(v3.y) + " " + to_string(v3.z) << "\n";
		file << "\t\tendloop\n";
		file << "\tendfacet\n";		
	}
	file << "endsolid " << fileName << "\n";

	return fileName;
}


std::string STLwrite::writeCube(const Shape& s, const std::string& filename) {
	
	std::ofstream file(filename);
	file << "solid " << filename << "\n";

	float x = s.x;
	float y = s.y;
	float w = s.width;
	float h = s.width;
	float d = s.width;

	auto writeFace = [&](Vec v1, Vec v2, Vec v3, Vec v4) {

		// triangle 1
		Vec N1 = normal(v1, v2, v3);
		file << "\tfacet normal " << N1.x << " " << N1.y << " " << N1.z << "\n";
		file << "\t\touter loop\n";
		file << "\t\t\tvertex " << v1.x << " " << v1.y << " " << v1.z << "\n";
		file << "\t\t\tvertex " << v2.x << " " << v2.y << " " << v2.z << "\n";
		file << "\t\t\tvertex " << v3.x << " " << v3.y << " " << v3.z << "\n";
		file << "\t\tendloop\n";
		file << "\tendfacet\n";

		// triangle 2
		Vec N2 = normal(v2, v3, v4);
		file << "\tfacet normal " << N2.x << " " << N2.y << " " << N2.z << "\n";
		file << "\t\touter loop\n";
		file << "\t\t\tvertex " << v2.x << " " << v2.y << " " << v2.z << "\n";
		file << "\t\t\tvertex " << v3.x << " " << v3.y << " " << v3.z << "\n";
		file << "\t\t\tvertex " << v4.x << " " << v4.y << " " << v4.z << "\n";
		file << "\t\tendloop\n";
		file << "\tendfacet\n";
		};

	// front
	writeFace({ x,y,0 }, { x + w,y,0 }, { x,y - h,0 }, { x + w,y - h,0 });

	// back
	writeFace({ x,y,-d }, { x + w,y,-d }, { x,y - h,-d }, { x + w,y - h,-d });

	// left
	writeFace({ x,y,0 }, { x,y,-d }, { x,y - h,0 }, { x,y - h,-d });

	// right
	writeFace({ x + w,y,0 }, { x + w,y,-d }, { x + w,y - h,0 }, { x + w,y - h,-d });

	// top
	writeFace({ x,y,0 }, { x + w,y,0 }, { x,y,-d }, { x + w,y,-d });

	// bottom
	writeFace({ x,y - h,0 }, { x + w,y - h,0 }, { x,y - h,-d }, { x + w,y - h,-d });

	file << "endsolid " << filename << "\n";

	return filename;
}

std::string STLwrite::writeCuboid(const Shape& s, const std::string& filename) {
	std::ofstream file(filename);
	file << "solid " << filename << "\n";

	float x = s.x, y = s.y, w = s.width, h = s.height, d = s.width;

	auto writeFace = [&](Vec v1, Vec v2, Vec v3, Vec v4) {
		// triangle 1
		Vec N1 = normal(v1, v2, v3);
		file << "\tfacet normal " << N1.x << " " << N1.y << " " << N1.z << "\n";
		file << "\t\touter loop\n";
		file << "\t\t\tvertex " << v1.x << " " << v1.y << " " << v1.z << "\n";
		file << "\t\t\tvertex " << v2.x << " " << v2.y << " " << v2.z << "\n";
		file << "\t\t\tvertex " << v3.x << " " << v3.y << " " << v3.z << "\n";
		file << "\t\tendloop\n";
		file << "\tendfacet\n";

		// triangle 2
		Vec N2 = normal(v2, v3, v4);
		file << "\tfacet normal " << N2.x << " " << N2.y << " " << N2.z << "\n";
		file << "\t\touter loop\n";
		file << "\t\t\tvertex " << v2.x << " " << v2.y << " " << v2.z << "\n";
		file << "\t\t\tvertex " << v3.x << " " << v3.y << " " << v3.z << "\n";
		file << "\t\t\tvertex " << v4.x << " " << v4.y << " " << v4.z << "\n";
		file << "\t\tendloop\n";
		file << "\tendfacet\n";
		};

	// front
	writeFace({ x,y,0 }, { x + w,y,0 }, { x,y - h,0 }, { x + w,y - h,0 });

	// back
	writeFace({ x,y,-d }, { x + w,y,-d }, { x,y - h,-d }, { x + w,y - h,-d });

	// left
	writeFace({ x,y,0 }, { x,y,-d }, { x,y - h,0 }, { x,y - h,-d });

	// right
	writeFace({ x + w,y,0 }, { x + w,y,-d }, { x + w,y - h,0 }, { x + w,y - h,-d });

	// top
	writeFace({ x,y,0 }, { x + w,y,0 }, { x,y,-d }, { x + w,y,-d });

	// bottom
	writeFace({ x,y - h,0 }, { x + w,y - h,0 }, { x,y - h,-d }, { x + w,y - h,-d });

	file << "endsolid " << filename << "\n";

	return filename;

}

std::string STLwrite::writeSphere(const Shape& s, const std::string& filename) {
	std::ofstream file(filename);

	file << "solid " << filename << "\n";

	float cx = s.x;
	float cy = s.y;
	float r = s.width;

	int slices = 36;
	int stacks = 18;

	for (int i = 0; i < stacks; i++) {
		float phi1 = M_PI * (-0.5f + (float)i / stacks);
		float phi2 = M_PI * (-0.5f + (float)(i + 1) / stacks);

		for (int j = 0; j < slices; j++) {
			float theta1 = 2.0f * M_PI * (float)j / slices;
			float theta2 = 2.0f * M_PI * (float)(j + 1) / slices;

			Vec v1 = {
				cx + r * cos(phi1) * cos(theta1),
				cy + r * cos(phi1) * sin(theta1),
				r * sin(phi1)
			};

			Vec v2 = {
				cx + r * cos(phi1) * cos(theta2),
				cy + r * cos(phi1) * sin(theta2),
				r * sin(phi1)
			};

			Vec v3 = {
				cx + r * cos(phi2) * cos(theta1),
				cy + r * cos(phi2) * sin(theta1),
				r * sin(phi2)
			};

			Vec v4 = {
				cx + r * cos(phi2) * cos(theta2),
				cy + r * cos(phi2) * sin(theta2),
				r * sin(phi2)
			};

			// triangle 1
			Vec N1 = normal(v1, v2, v3);
			file << "\tfacet normal " << N1.x << " " << N1.y << " " << N1.z << "\n";
			file << "\t\touter loop\n";
			file << "\t\t\tvertex " << v1.x << " " << v1.y << " " << v1.z << "\n";
			file << "\t\t\tvertex " << v2.x << " " << v2.y << " " << v2.z << "\n";
			file << "\t\t\tvertex " << v3.x << " " << v3.y << " " << v3.z << "\n";
			file << "\t\tendloop\n";
			file << "\tendfacet\n";

			// triangle 2
			Vec N2 = normal(v2, v3, v4);
			file << "\tfacet normal " << N2.x << " " << N2.y << " " << N2.z << "\n";
			file << "\t\touter loop\n";
			file << "\t\t\tvertex " << v2.x << " " << v2.y << " " << v2.z << "\n";
			file << "\t\t\tvertex " << v3.x << " " << v3.y << " " << v3.z << "\n";
			file << "\t\t\tvertex " << v4.x << " " << v4.y << " " << v4.z << "\n";
			file << "\t\tendloop\n";
			file << "\tendfacet\n";
		}
	}

	file << "endsolid " << filename << "\n";

	return filename;
}