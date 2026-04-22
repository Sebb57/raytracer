/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Utils.cpp
*/

#include "Utils.hpp"
#include <cmath>
#include <numbers>

double RayTracer::Utils::toRadians(double angle)
{
    return angle * std::numbers::pi_v<double> / 180.0;
}
