/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Color.cpp
*/

#include "RayTracer/Color.hpp"

RayTracer::Color::Color(double r, double g, double b, double a) : r(r), g(g), b(b), a(a)
{}

RayTracer::Color::Color(double r, double g, double b, double a, MaterialType material) : r(r), g(g), b(b), a(a), material(material)
{}

RayTracer::Color RayTracer::Color::mixColor(const Color& left, const Color& right)
{
    return Color(
        left.r * right.r / 255.0,
        left.g * right.g / 255.0,
        left.b * right.b / 255.0,
        255
    );
}

RayTracer::Color RayTracer::Color::operator+=(const Color& other)
{
    this->r += other.r;
    this->g += other.g;
    this->b += other.b;
    return *this;
}

RayTracer::Color RayTracer::Color::operator*(double value) const
{
    return Color(
        this->r * value,
        this->g * value,
        this->b * value,
        this->a
    );
}
