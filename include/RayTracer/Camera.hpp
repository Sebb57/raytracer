/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Camera.hpp
*/

#pragma once
#ifndef CAMERA_HPP_
    #define CAMERA_HPP_

#include "Math/Point3D.hpp"
#include "Math/Vector3D.hpp"
#include "RayTracer/Rectangle3D.hpp"
#include "RayTracer/Ray.hpp"

namespace RayTracer {

class Camera {
    Math::Point3D _origin;
    Math::Vector3D _rotation;
    double _fov;
    double _aspectRatio;

    public:
        Camera() : _origin(0.0, 0.0, 0.0), _rotation(0.0, 0.0, 0.0), _fov(60.0), _aspectRatio(1.0) {}
        Camera(Math::Point3D origin, Math::Vector3D rotation, double fov, double aspectRatio) : _origin(origin), _rotation(rotation), _fov(fov), _aspectRatio(aspectRatio) {}


        Ray ray(double u, double v) const;
};

}

#endif /* CAMERA_HPP_ */
