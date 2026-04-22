/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** IShape.hpp
*/

#pragma once
#ifndef ISHAPE_HPP_
    #define ISHAPE_HPP_

namespace RayTracer {

class Ray;
struct HitRecord;

class IShape {
    public:
        virtual ~IShape() = default;
        virtual bool hits(const Ray& ray, HitRecord& rec) const = 0;
    };

}

#endif /* ISHAPE_HPP_ */
