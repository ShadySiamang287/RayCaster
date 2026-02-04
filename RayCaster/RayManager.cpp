#include "RayManager.h"
#include <algorithm>
#include <limits>

RayManager::RayManager(Ray targetRay)
{
	ray = targetRay;
}

bool RayManager::successfulCollision()
{
	return !rayHits.empty();
}

void RayManager::traceRay(Mesh mesh)
{
	RayHit result;
	result.hit = false;
	result.distance = std::numeric_limits<float>::max();

	for (uint32_t i = 0; i < mesh.indices.size(); i += 3) {
		glm::vec3 v0 = mesh.vertices[mesh.indices[i]].position;
		glm::vec3 v1 = mesh.vertices[mesh.indices[i + 1]].position;
		glm::vec3 v2 = mesh.vertices[mesh.indices[i + 2]].position;

		float t, u, v;

		if (rayTriangleIntersect(v0, v1, v2, t, u, v)) {
			if (t < result.distance) {
				result.hit = true;
				result.distance = t;
				result.colour = mesh.vertices[mesh.indices[i]].colour;
				result.normal = mesh.vertices[mesh.indices[i]].normal;
			}
		}
	}
}

glm::vec4 RayManager::getColour()
{
	std::sort(rayHits.begin(), rayHits.end(), [](const auto& a, const auto& b) {return a.distance < b.distance; });

	return rayHits[0].colour;
}

bool RayManager::rayTriangleIntersect(const glm::vec3& v0, const glm::vec3& v1, const glm::vec3& v2, float& t, float& u, float& v)
{
	const float EPSILON = std::numeric_limits<float>::epsilon();

	const glm::vec3 edge1 = v1 - v0;
	const glm::vec3 edge2 = v2 - v0;

	const glm::vec3 h = glm::cross(ray.vector, edge2);
	const float determinate = glm::dot(edge1, h);

	if (determinate > -EPSILON && determinate < EPSILON) {
		return false;
	}

	const float inverseDeterminate = 1.0f / determinate;

	const glm::vec3 s = ray.origin - v0;
	u = inverseDeterminate * glm::dot(s, h);

	if (u < 0.0f || u > 1.0f) {
		return false;
	}

	const glm::vec3 q = glm::cross(s, edge1);
	v = inverseDeterminate * glm::dot(ray.vector, q);

	if (v < 0.0f || u + v > 1.0f) {
		return false;
	}

	t = inverseDeterminate * glm::dot(edge2, q);

	return t > EPSILON;
}
