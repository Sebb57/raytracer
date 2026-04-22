/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Rectangle3D.cpp
*/

#include "RayTracer/Rectangle3D.hpp"

RayTracer::Rectangle3D::Rectangle3D(Math::Point3D origin, Math::Vector3D bottom_side, Math::Vector3D left_side)
    : _origin(origin), _bottom_side(bottom_side), _left_side(left_side)
{}

Math::Point3D RayTracer::Rectangle3D::pointAt(double u, double v) const
{
    return this->_origin + (this->_bottom_side * u + this->_left_side * v);
}
