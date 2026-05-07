#pragma once
#include "Shape.h"
#include<string>

class STLwrite
{

public:
	std::string writeQuad(const Shape& s, const std::string& filename = "");
	std::string writeCircle(const Shape& s, const std::string& filename = "");
	std::string writeCube(const Shape& s, const std::string& filename = "");
	std::string writeCuboid(const Shape& s, const std::string& filename = "");
	std::string writeSphere(const Shape& s, const std::string& filename = "");
};

