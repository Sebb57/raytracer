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

class ILight {
    public:
        ILight() = default;
        virtual ~ILight() = default;
        virtual Color compute(const HitRecord& hit) = 0;    
};

class ALight : public ILight {
    protected:
        double _intensity;
        Color _color;
    public:
        ALight(double intensity, const Color& color) : _intensity(intensity), _color(color) {}
        ~ALight() override = default;
};

class DirectLight : public ALight {
    Math::Point3D _pos;
    public:
        DirectLight(double intensity, const Color& color, Math::Point3D pos) : ALight(intensity, color), _pos(pos) {}

        Color compute(const HitRecord& hit) final;
};

class AmbientLight : public ALight {
    public:
        AmbientLight(double intensity, const Color& color) : ALight(intensity, color) {}

        Color compute(const HitRecord& hit) final;
};

}

#endif /* LIGHTS_HPP_ */
