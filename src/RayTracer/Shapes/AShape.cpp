/*
** EPITECH PROJECT, 2026
** Quentin
** File description:
** AShape
*/

#include "RayTracer/AShape.hpp"

void RayTracer::AShape::translate(const Math::Vector3D& vec) {
    this->_origin.x += vec.x;
    this->_origin.y += vec.y;
    this->_origin.z += vec.z;
    this->_transformCount++;
}

void RayTracer::AShape::rotate(const Math::Vector3D& rotation) {
    Math::Vector3D rotated = this->_direction.rotate(rotation);

    if (rotated.length() < 1e-9)
        return;
    this->_direction = rotated.normalize();
    this->_transformCount++;
}

void RayTracer::AShape::scale(const Math::Vector3D& scaler) {
    this->_scale = this->_scale * scaler;
}
