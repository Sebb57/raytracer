/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Point.hpp
*/

#pragma once
#ifndef POINT_HPP_
    #define POINT_HPP_

#include "Math/Vector3D.hpp"

namespace Math {

class Point3D {
    public:
        double x = 0;
        double y = 0;
        double z = 0;

        Point3D() = default;
        Point3D(double x, double y, double z);
        ~Point3D() = default;

        Point3D operator+(const Vector3D vect) const;
        Point3D& operator+=(const Vector3D vect) noexcept;
        Point3D operator-(const Vector3D vect) const;
        Vector3D operator-(const Point3D other) const;
        Point3D& operator-=(const Vector3D vect) noexcept;
        Point3D& operator=(const Vector3D vect) noexcept;
};

}

#endif /* POINT_HPP_ */
