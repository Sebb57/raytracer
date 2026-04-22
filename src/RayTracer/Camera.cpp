/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Camera.cpp
*/

#include "RayTracer/Camera.hpp"
#include "Utils.hpp"
#include <cmath>

RayTracer::Ray RayTracer::Camera::ray(double u, double v) const
{
    double scale = std::tan(RayTracer::Utils::toRadians(_fov) / 2.0);
    double px = (2.0 * u - 1.0) * _aspectRatio * scale;
    double py = (1.0 - 2.0 * v) * scale;
    Math::Vector3D direction(px, py, -1.0);

    direction = direction.rotate(this->_rotation);
    return Ray(_origin, direction);
}
