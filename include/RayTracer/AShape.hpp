/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** AShape.hpp
*/

#pragma once
#ifndef ASHAPE_HPP_
    #define ASHAPE_HPP_

#include "RayTracer/Color.hpp"
#include "RayTracer/AABB.hpp"
#include "RayTracer/IShape.hpp"
#include "Math.hpp"
#include <optional>

namespace RayTracer {

class AShape : public IShape {
    protected:
        Math::Point3D _origin;
        Color _color;
        Math::Vector3D _direction;
        std::size_t _transformCount = 0;
        Math::Vector3D _scale;

    public:
        AShape() : _color(255, 255, 255, 255) {}
        AShape(const Math::Point3D& origin, const Color& color, Math::Vector3D vec, Math::Vector3D scale) : _origin(origin), _color(color), _direction(vec), _scale(scale){}
        virtual ~AShape() = default;
        std::optional<AABB> boundingBox() const override { return std::nullopt; }
        std::size_t transformCount() const override { return this->_transformCount; }
        virtual void translate(const Math::Vector3D& vec) override;
        virtual void rotate(const Math::Vector3D& rotation) override;
        virtual void scale(const Math::Vector3D& scaler) override;
};

}

#endif /* ASHAPE_HPP_ */
