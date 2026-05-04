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
    double _scale;
    Math::Vector3D _horizontal;
    Math::Vector3D _vertical;
    Math::Vector3D _forward;
    static constexpr double MOVE_STEP = 0.1;

    public:
        Camera();
        Camera(Math::Point3D origin, Math::Vector3D rotation, double fov, double aspectRatio);

        Ray ray(double u, double v) const;
        void moveLeft() { this->_origin.x += -MOVE_STEP; }
        void moveRight() { this->_origin.x += MOVE_STEP; }
        void moveForward() { this->_origin.z +=-MOVE_STEP; }
        void moveBackward() { this->_origin.z += MOVE_STEP; }
        void moveUp() { this->_origin.y += MOVE_STEP; }
        void moveDown() { this->_origin.y += -MOVE_STEP; }

};

}

#endif /* CAMERA_HPP_ */
