/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Torus.cpp
*/

#include "RayTracer/Torus.hpp"
#include <cmath>
#include <limits>

RayTracer::Torus::Torus(Math::Point3D origin, const RayTracer::Color& color, double radius, double width) : AShape(origin, color), _radius(radius), _width(width)
{}

bool RayTracer::Torus::hits(const Ray& ray, HitRecord& rec) const
{
    (void)ray;
    (void)rec;
    return 0.0;
}
