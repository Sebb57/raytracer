/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Camera.cpp
*/

#include "RayTracer/Camera.hpp"
#include "Utils.hpp"
#include <cmath>
#include <iostream>
RayTracer::Camera::Camera() : _origin(0.0, 0.0, 0.0), _rotation(0.0, 0.0, 0.0), _fov(60.0), _aspectRatio(1.0)
{
    this->_scale = std::tan(RayTracer::Utils::toRadians(this->_fov) / 2.0);
    this->updateOrientationVectors();
}

RayTracer::Camera::Camera(Math::Point3D origin, Math::Vector3D rotation, double fov, double aspectRatio) : _origin(origin), _rotation(rotation), _fov(fov), _aspectRatio(aspectRatio)
{
    this->_scale = std::tan(RayTracer::Utils::toRadians(this->_fov) / 2.0);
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

void RayTracer::Camera::inputreleased(Event::Key key) {
    switch (key) {
        case Event::Key::Left:
            this->Left = false;
            return;
        case Event::Key::Q:
            this->Q = false;
            return;
        case Event::Key::Right:
            this->Right = false;
            return;
        case Event::Key::D:
            this->D = false;
            return;
        case Event::Key::Z:
            this->Z = false;
            return;
        case Event::Key::A:
            this->A = false;
            return;
        case Event::Key::S:
            this->S = false;
            return;
        case Event::Key::E:
            this->E = false;
            return;
        case Event::Key::Space:
            this->Space = false;
            return;
        case Event::Key::Up:
            this->Up = false;
            return;
        case Event::Key::Shift:
            this->Shift = false;
            return;
        case Event::Key::Down:
            this->Down = false;
            return;
        default: 
            return;
    }
}

void RayTracer::Camera::inputpressed(Event::Key key) {
    switch (key) {
        case Event::Key::Left:
            this->Left = true;
            return;
        case Event::Key::Q:
            this->Q = true;
            return;
        case Event::Key::Right:
            this->Right = true;
            return;
        case Event::Key::D:
            this->D = true;
            return;
        case Event::Key::Z:
            this->Z = true;
            return;
        case Event::Key::A:
            this->A = true;
            return;
        case Event::Key::S:
            this->S = true;
            return;
        case Event::Key::E:
            this->E = true;
            return;
        case Event::Key::Space:
            this->Space = true;
            return;
        case Event::Key::Up:
            this->Up = true;
            return;
        case Event::Key::Shift:
            this->Shift = true;
            return;
        case Event::Key::Down:
            this->Down = true;
            return;
        default: 
            return;
    }
}

void RayTracer::Camera::move()
{
    Math::Vector3D movement(0.0, 0.0, 0.0);

    // AVANT / ARRIÈRE (Z / S)
    movement += this->_forward * (this->Z - this->S);

    // DROITE / GAUCHE (D / Q)
    movement += this->_horizontal * (this->D - this->Q);

    // HAUT / BAS (Space / Shift)
    movement += this->_vertical * (this->Space - this->Shift);

    // Normalisation (optionnel mais recommandé)
    if (movement.length() > 0.0)
        movement = movement.normalize();

    // Application du déplacement
    this->_origin += movement * MOVE_STEP;

    // ROTATIONS (inchangées)
    this->_rotation.y += ROT_STEP * (this->Left - this->Right);
    this->_rotation.x += ROT_STEP * (this->Up - this->Down);
    this->_rotation.z += ROT_STEP * (this->A - this->E);

    // Mise à jour des vecteurs
    this->updateOrientationVectors();
}