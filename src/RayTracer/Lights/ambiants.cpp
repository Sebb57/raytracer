/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Lights.cpp
*/

#include "RayTracer/Lights.hpp"
#include "RayTracer/IShape.hpp"
#include "RayTracer/Color.hpp"
#include "RayTracer/Ray.hpp"

RayTracer::Color RayTracer::AmbientLight::compute(const HitRecord& hit, const std::vector<IShape*>& infiniteShapes, const BVH& bvh) const
{
    (void)infiniteShapes;
    (void)bvh;
    return RayTracer::Color::mixColor(hit.color, this->_color) * this->_intensity;
}
