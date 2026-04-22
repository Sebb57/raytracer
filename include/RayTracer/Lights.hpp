/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Lights.hpp
*/

#pragma once
#ifndef LIGHTS_HPP_
    #define LIGHTS_HPP_

#include "Math/Point3D.hpp"
#include "Math/Vector3D.hpp"
#include "RayTracer/Color.hpp"
#include "RayTracer/Ray.hpp"
#include <memory>
#include <vector>

namespace RayTracer {

class DirectLight {
    public:
        Math::Point3D pos;
        double intensity;
        Color color;

        DirectLight(Math::Point3D pos, double intensity, const Color& color) : pos(pos), intensity(intensity), color(color) {}

        double compute(const HitRecord& hit);
};

class AmbientLight {
    public:
        double intensity;
        Color color;

        AmbientLight(double intensity, const Color& color) : intensity(intensity), color(color) {}

        Color shade(const HitRecord& hit, const std::vector<std::unique_ptr<DirectLight>>& lights);
};

}

#endif /* LIGHTS_HPP_ */
