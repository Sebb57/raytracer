/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Utils.cpp
*/

#include "Utils.hpp"
#include "RayTracer/Ray.hpp"
#include <algorithm>
#include <cmath>
#include <ctime>
#include <numbers>
#include <string>

double RayTracer::Utils::toRadians(double angle)
{
    return angle * std::numbers::pi_v<double> / 180.0;
}

std::string RayTracer::Utils::getTime()
{
    time_t tt;
    struct tm* ti;
    time(&tt);
    ti = localtime(&tt);
    std::string time = asctime(ti);
    std::replace(time.begin(), time.end(), ' ', '_');
    time.resize(time.length() - 2);
    return time;
}
