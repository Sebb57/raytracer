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
#include "RayTracer/BVH.hpp"
#include "RayTracer/Color.hpp"
#include <memory>
#include <vector>
#include <random>
#include <functional>

namespace RayTracer {

void setCameraMoving(bool moved);
bool isCameraMoving();

struct HitRecord;
class IShape;

class ILight {
    public:
        ILight() = default;
        virtual ~ILight() = default;
        virtual Color compute(const HitRecord& hit, const std::vector<IShape*>& infiniteShapes, const BVH& bvh) const = 0;
};

class ALight : public ILight {
    protected:
        double _intensity;
        Color _color;

        std::linear_congruential_engine<uint32_t, 1664525u, 1013904223u, 0> OptimizedRand() const;
        Math::Vector3D randomInSphere() const;
    public:
        ALight(double intensity, const Color& color) : _intensity(intensity), _color(color) {}
        ~ALight() override = default;

};

class DirectLight : public ALight {
    Math::Point3D _pos;
    double _radius;

    public:
        DirectLight(double intensity, const Color& color, Math::Point3D pos, double radius) : ALight(intensity, color), _pos(pos), _radius(radius) {}

        Color compute(const HitRecord& hit, const std::vector<IShape*>& infiniteShapes, const BVH& bvh) const final;
};

class PointLight : public ALight {
    Math::Point3D _pos;
    double _radius;

    public:
        PointLight(double intensity, const Color& color, Math::Point3D pos, double radius) : ALight(intensity, color), _pos(pos), _radius(radius) {}

        Color compute(const HitRecord& hit, const std::vector<IShape*>& infiniteShapes, const BVH& bvh) const final;
};

class FluctuatingLight : public ALight {
    Math::Point3D _pos;
    double _radius;
    std::function<double(int)> _func;

    public:
        FluctuatingLight(double intensity, const Color& color, Math::Point3D pos, double radius, std::function<double(int)> func) : ALight(intensity, color), _pos(pos), 
                                                                                                                                    _radius(radius), _func(func) {}

        Color compute(const HitRecord& hit, const std::vector<IShape*>& infiniteShapes, const BVH& bvh) const final;
};

class AmbientLight : public ALight {
    public:
        AmbientLight(double intensity, const Color& color) : ALight(intensity, color) {}

        Color compute(const HitRecord& hit, const std::vector<IShape*>& infiniteShapes, const BVH& bvh) const final;
};

}

#endif /* LIGHTS_HPP_ */
