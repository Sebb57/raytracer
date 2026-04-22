/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Rectangle3D.hpp
*/

#pragma once
#ifndef RECTANGLE3D_HPP_
    #define RECTANGLE3D_HPP_

#include "Math/Point3D.hpp"
#include "Math/Vector3D.hpp"

namespace RayTracer {

class Rectangle3D {
    Math::Point3D _origin;
    Math::Vector3D _bottom_side;
    Math::Vector3D _left_side;

    public:
        Rectangle3D() = default;
        Rectangle3D(Math::Point3D origin, Math::Vector3D bottom_side, Math::Vector3D left_side);
        ~Rectangle3D() = default;

        Math::Point3D pointAt(double u, double v) const;
};

}

#endif /* RECTANGLE3D_HPP_ */
