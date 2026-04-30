/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Vector3D.cpp
*/

#include "Math/Vector3D.hpp"
#include "Utils.hpp"
#include <cmath>

Math::Vector3D::Vector3D(double x, double y, double z) : x(x), y(y), z(z)
{}

double Math::Vector3D::length() const noexcept
{
    return std::sqrt(std::pow(this->x, 2) + std::pow(this->y, 2) + std::pow(this->z, 2));
}

double Math::Vector3D::dot(const Vector3D other) const noexcept
{
    return this->x * other.x + this->y * other.y + this->z * other.z;
}

Math::Vector3D Math::Vector3D::normalize() const
{
    double len = this->length();

    if (len == 0.0)
        return Vector3D(0.0, 0.0, 0.0);
    return Vector3D(this->x / len, this->y / len, this->z / len);
}

Math::Vector3D Math::Vector3D::cross(const Vector3D& a, const Vector3D& b) noexcept
{
    return Vector3D(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

Math::Vector3D Math::Vector3D::rotateX(double angle)
{
    double rad = RayTracer::Utils::toRadians(angle);
    double c = std::cos(rad);
    double s = std::sin(rad);

    return Math::Vector3D(this->x, this->y * c - this->z * s, this->y * s + this->z * c);
}

Math::Vector3D Math::Vector3D::rotateY(double angle)
{
    double rad = RayTracer::Utils::toRadians(angle);
    double c = std::cos(rad);
    double s = std::sin(rad);

    return Math::Vector3D(this->x * c + this->z * s, this->y, -this->x * s + this->z * c);
}

Math::Vector3D Math::Vector3D::rotateZ(double angle)
{
    double rad = RayTracer::Utils::toRadians(angle);
    double c = std::cos(rad);
    double s = std::sin(rad);

    return Math::Vector3D(this->x * c - this->y * s, this->x * s + this->y * c, this->z);
}

Math::Vector3D Math::Vector3D::rotate(const Vector3D& rotation)
{
    Math::Vector3D out = this->rotateX(rotation.x);

    out = out.rotateY(rotation.y);
    out = out.rotateZ(rotation.z);
    return out;
}

Math::Vector3D Math::Vector3D::operator+(const Vector3D other) const
{
    return Vector3D(this->x + other.x, this->y + other.y, this->z + other.z);
}

Math::Vector3D& Math::Vector3D::operator+=(const Vector3D other) noexcept
{
    this->x += other.x;
    this->y += other.y;
    this->z += other.z;
    return *this;
}

Math::Vector3D Math::Vector3D::operator-(const Vector3D other) const
{
    return Vector3D(this->x - other.x, this->y - other.y, this->z - other.z);
}

Math::Vector3D& Math::Vector3D::operator-=(const Vector3D other) noexcept
{
    this->x -= other.x;
    this->y -= other.y;
    this->z -= other.z;
    return *this;
}

Math::Vector3D Math::Vector3D::operator*(const Vector3D other) const
{
    return Vector3D(this->x * other.x, this->y * other.y, this->z * other.z);
}

Math::Vector3D Math::Vector3D::operator*(double value) const
{
    return Vector3D(this->x * value, this->y * value, this->z * value);
}

Math::Vector3D& Math::Vector3D::operator*=(const Vector3D other) noexcept
{
    this->x *= other.x;
    this->y *= other.y;
    this->z *= other.z;
    return *this;
}

Math::Vector3D& Math::Vector3D::operator*=(double value) noexcept
{
    this->x *= value;
    this->y *= value;
    this->z *= value;
    return *this;
}

Math::Vector3D Math::Vector3D::operator/(const Vector3D other) const
{
    if (other.x == 0 || other.y == 0 || other.z == 0)
        throw DivisionByZeroException();
    return Vector3D(this->x / other.x, this->y / other.y, this->z / other.z);
}

Math::Vector3D Math::Vector3D::operator/(double value) const
{
    if (value == 0)
        throw DivisionByZeroException();
    return Vector3D(this->x / value, this->y / value, this->z / value);
}

Math::Vector3D& Math::Vector3D::operator/=(const Vector3D other)
{
    if (other.x == 0 || other.y == 0 || other.z == 0)
        throw DivisionByZeroException();
    this->x /= other.x;
    this->y /= other.y;
    this->z /= other.z;
    return *this;
}

Math::Vector3D& Math::Vector3D::operator/=(double value)
{
    if (value == 0)
        throw DivisionByZeroException();
    this->x /= value;
    this->y /= value;
    this->z /= value;
    return *this;
}
