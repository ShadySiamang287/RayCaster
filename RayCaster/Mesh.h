#pragma once
#include <glm/glm.hpp>
#include <vector>

struct Vertex{
	glm::vec3 position;
	glm::vec3 normal;
	glm::vec4 colour;
};

class Mesh
{
public:
	std::vector<Vertex> vertices;
	std::vector<std::uint32_t> indices;
};

