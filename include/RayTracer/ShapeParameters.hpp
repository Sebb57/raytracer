/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** ShapeFactory
*/

#pragma once
#ifndef SHAPEFACTORY_HPP_
    #define SHAPEFACTORY_HPP_

#include "Math/Point3D.hpp"
#include "Math/Vector3D.hpp"
#include "RayTracer/Color.hpp"

namespace RayTracer {

struct ShapeParameters {
    Math::Point3D origin = Math::Point3D(0.0, 0.0, 0.0);
    Color color = Color(255, 255, 255, 255, RayTracer::PLAIN);
    Math::Vector3D direction = Math::Vector3D(1.0, 0.0, 0.0);
    Math::Vector3D normal = Math::Vector3D(0.0, 1.0, 0.0);
    Math::Vector3D scale = Math::Vector3D(1.0, 1.0, 1.0);
    double radius = 1.0;
    double height = 1.0;
    double width = 1.0;
};

}

#endif /* SHAPEFACTORY_HPP_ */
