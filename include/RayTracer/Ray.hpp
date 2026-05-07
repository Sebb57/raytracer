/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Ray.hpp
*/

#pragma once
#ifndef RAY_HPP_
    #define RAY_HPP_

#include "Math/Point3D.hpp"
#include "Math/Vector3D.hpp"
#include "RayTracer/Color.hpp"
#include <memory>
#include <vector>

namespace RayTracer {

class ILight;
class IShape;

struct HitRecord {
    Math::Point3D point;
    Math::Vector3D normal;
    Color color;
    double t;
};

class Ray {
    Math::Vector3D reflect(const Math::Vector3D &v, const Math::Vector3D &n) { return v - n * (2.0 * v.dot(n)); }
    bool refract(const Math::Vector3D& d, const Math::Vector3D& n, double ior, Math::Vector3D& refrDir);
    RayTracer::Color computeLights(const RayTracer::HitRecord &hit, const std::vector<std::unique_ptr<RayTracer::IShape>> &scene, const std::vector<std::unique_ptr<RayTracer::ILight>> &lights);
    RayTracer::Color computeSky();
    RayTracer::Color computeMirror(RayTracer::HitRecord closest, const std::vector<std::unique_ptr<RayTracer::IShape>> &scene, const std::vector<std::unique_ptr<RayTracer::ILight>> &lights, int depth);
    RayTracer::Color computeGlass(RayTracer::HitRecord closest, const std::vector<std::unique_ptr<RayTracer::IShape>> &scene, const std::vector<std::unique_ptr<RayTracer::ILight>> &lights, int depth);

    public:
        Math::Point3D origin;
        Math::Vector3D direction;

        Ray() = default;
        Ray(Math::Point3D origin, Math::Vector3D direction);
        ~Ray() = default;

        Math::Point3D at(double t) const { return this->origin + (this->direction * t); }
        RayTracer::Color traceRay(const std::vector<std::unique_ptr<RayTracer::IShape>> &scene, const std::vector<std::unique_ptr<RayTracer::ILight>> &lights, int depth);

};

}

#endif /* RAY_HPP_ */
