/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Ray.cpp
*/

#include "RayTracer/Ray.hpp"
#include "Utils.hpp"

RayTracer::Ray::Ray(Math::Point3D origin, Math::Vector3D direction) : origin(origin), direction(direction.normalize())
{}
