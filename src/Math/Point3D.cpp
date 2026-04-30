/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Point3D.cpp
*/

#include "Math/Point3D.hpp"

Math::Point3D::Point3D(double x, double y, double z) : x(x), y(y), z(z)
{}

Math::Point3D Math::Point3D::operator+(const Vector3D vect) const
{
    return Point3D(this->x + vect.x, this->y + vect.y, this->z + vect.z);
}

Math::Point3D& Math::Point3D::operator+=(const Vector3D vect) noexcept
{
    this->x += vect.x;
    this->y += vect.y;
    this->z += vect.z;
    return *this;
}

Math::Point3D Math::Point3D::operator-(const Vector3D vect) const
{
    return Point3D(this->x - vect.x, this->y - vect.y, this->z - vect.z);
}

Math::Vector3D Math::Point3D::operator-(const Point3D other) const
{
    return Vector3D(this->x - other.x, this->y - other.y, this->z - other.z);
}

Math::Point3D& Math::Point3D::operator-=(const Vector3D vect) noexcept
{
    this->x -= vect.x;
    this->y -= vect.y;
    this->z -= vect.z;
    return *this;
}

Math::Point3D& Math::Point3D::operator=(const Vector3D vect) noexcept
{
    this->x = vect.x;
    this->y = vect.y;
    this->z = vect.z;
    return *this;
}
