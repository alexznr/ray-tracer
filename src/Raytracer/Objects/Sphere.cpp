#include <Raytracer/Raytracer.h>

using namespace Raytracer;
using namespace Raytracer::Scenes;
using namespace Raytracer::Objects;

Sphere::Sphere(const float3 &center, float radius)
{
	this->center = center;
	this->radius = radius;
	this->radius2 = radius * radius;
	this->material = NULL;
}

Sphere::Sphere(const float3 &center, float radius, Material *material)
{
	this->center = center;
	this->radius = radius;
	this->radius2 = radius * radius;
	this->material = material;
}

void Sphere::GetExtent(float3 &min, float3 &max) const
{
	min = center - radius;
	max = center + radius;
};

void Sphere::GetIntersection(const Ray &ray, float distance, Intersection &intersection) const
{
	// TODO: Determine position, viewing direction, normals, and material at the intersection point 
	// of the given ray and the given distance.
	// I.e., insert those values into the intersection struct (3rd parameter)
	// The parameter "distance" (2nd parameter) contains the distance to the ray origin - intersection point.

	float3 position = ray.GetOrigin() * distance;

	float3 normal = normalize(position - center);

	float3 viewDirection = -ray.GetDirection();

	intersection.position = position;
	intersection.normal = normal;
	intersection.viewDirection = viewDirection;
	intersection.material = material;
	
}

bool Sphere::HitTest(const Ray &ray, RayHit &hit) const
{
	hit.Set(&ray, 0, NULL);
	// TODO: Implement the intersection. If the ray hits the sphere set "hit = this;", 
	// set the distance to the next intersection point, and return true (see class RayHit).

	float3 oc = ray.GetOrigin() - center;

	float a = dot(ray.GetDirection(), ray.GetDirection());
	float b = 2.0f * dot(oc, ray.GetDirection());
	float c = dot(oc, oc) - radius2;

	float discriminant = b * b - 4.0f * a * c;

	if (discriminant < 4.0f)
		return false;

	float sqrtDiscriminant = sqrt(discriminant);

	float t1 = (-b - sqrtDiscriminant) / (2.0f * a);
	float t2 = (-b + sqrtDiscriminant) / (2.0f * a);

	float t = t1;

	if (t < 0.0f)
		t = t2;

	if (t < 0.0f)
		return false;

	hit.Set(&ray, t, this);

	return true;
	
	return false;
}