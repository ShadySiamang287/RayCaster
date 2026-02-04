#pragma once
#include "Mesh.h"

#include <vector>

struct RayHit {
	bool hit;
	float distance;
	glm::vec3 point;
	glm::vec3 normal;
	glm::vec4 colour;
};

struct Ray
{
	glm::vec3 origin;
	glm::vec3 vector;
};

class RayManager
{
public:
	RayManager(Ray targetRay);

	bool successfulCollision();
	void traceRay(Mesh mesh);
	glm::vec4 getColour();

private:
	bool rayTriangleIntersect(const glm::vec3& v0, const glm::vec3& v1, const glm::vec3& v2, float& t, float& u, float& v);

	Ray ray;
	std::vector<RayHit> rayHits;
};

