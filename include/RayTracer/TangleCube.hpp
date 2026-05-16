/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** TangleCube.hpp
*/

#ifndef TANGLECUBE_HPP_
    #define TANGLECUBE_HPP_

#include "AShape.hpp"
#include "Color.hpp"
#include <optional>

namespace RayTracer {

class TangleCube : public AShape {

public:
    TangleCube() = default;
    TangleCube(Math::Point3D origin, const RayTracer::Color& color, Math::Vector3D direction, Math::Vector3D scale) : AShape(origin, color, direction, scale){};
    ~TangleCube() = default;

    bool hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const override;
    std::optional<AABB> boundingBox() const override;
};

}

#endif /* TANGLECUBE_HPP_ */
