/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Camera.cpp
*/

#include "RayTracer/Camera.hpp"
#include "Utils.hpp"
#include <cmath>

RayTracer::Camera::Camera() : _origin(0.0, 0.0, 0.0), _rotation(0.0, 0.0, 0.0), _fov(60.0), _aspectRatio(1.0)
{
    this->_scale = std::tan(RayTracer::Utils::toRadians(this->_fov) / 2.0);
    this->viewMode = false;
    this->updateOrientationVectors();
}

RayTracer::Camera::Camera(Math::Point3D origin, Math::Vector3D rotation, double fov, double aspectRatio) : _origin(origin), _rotation(rotation), _fov(fov), _aspectRatio(aspectRatio)
{
    this->_scale = std::tan(RayTracer::Utils::toRadians(this->_fov) / 2.0);
    this->viewMode = false;
    this->updateOrientationVectors();
}

void RayTracer::Camera::updateOrientationVectors()
{
    this->_horizontal = Math::Vector3D(1.0, 0.0, 0.0).rotate(this->_rotation);
    this->_vertical = Math::Vector3D(0.0, 1.0, 0.0).rotate(this->_rotation);
    this->_forward = Math::Vector3D(0.0, 0.0, -1.0).rotate(this->_rotation);
}

RayTracer::Ray RayTracer::Camera::ray(double u, double v) const
{
    const double px = (2.0 * u - 1.0) * this->_aspectRatio * this->_scale;
    const double py = (1.0 - 2.0 * v) * this->_scale;
    const Math::Vector3D direction = this->_forward + (this->_horizontal * px) + (this->_vertical * py);

    return Ray(this->_origin, direction);
}

void RayTracer::Camera::moveLeft() {
    if (this->viewMode) {
        this->_rotation.y += ROT_STEP;
        this->updateOrientationVectors();
        return;
    }
    this->_origin.x += -MOVE_STEP;
}
void RayTracer::Camera::moveRight() {
    if (this->viewMode) {
        this->_rotation.y -= ROT_STEP;
        this->updateOrientationVectors();
        return;
    }
    this->_origin.x += MOVE_STEP; 
}
void RayTracer::Camera::moveForward() {
    if (this->viewMode) {
        this->_rotation.z -= ROT_STEP;
        this->updateOrientationVectors();
        return;
    }
    this->_origin.z +=-MOVE_STEP;
}
void RayTracer::Camera::moveBackward() {
    if (this->viewMode) {
        this->_rotation.z += ROT_STEP;
        this->updateOrientationVectors();
        return;
    }
    this->_origin.z += MOVE_STEP;
}
void RayTracer::Camera::moveUp() {
    if (this->viewMode) {
        this->_rotation.x += ROT_STEP;
        this->updateOrientationVectors();
        return;
    }
    this->_origin.y += MOVE_STEP;
}
void RayTracer::Camera::moveDown() {
    if (this->viewMode) {
        this->_rotation.x -= ROT_STEP;
        this->updateOrientationVectors();
        return;
    }
    this->_origin.y += -MOVE_STEP;
}
