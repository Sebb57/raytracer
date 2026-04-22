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
#include "RayTracer/IShape.hpp"

namespace RayTracer {

class AShape : public IShape {
    protected:
        Math::Point3D _origin;
        Color _color;

    public:
        AShape() : _color(255, 255, 255, 255) {}
        AShape(const Math::Point3D& origin, const Color& color) : _origin(origin), _color(color) {}
        virtual ~AShape() = default;
        virtual void translate(Math::Vector3D vec);
};

}

#endif /* ASHAPE_HPP_ */
