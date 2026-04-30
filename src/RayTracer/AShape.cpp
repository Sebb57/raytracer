/*
** EPITECH PROJECT, 2026
** Quentin
** File description:
** AShape
*/

#include "RayTracer/AShape.hpp"

void RayTracer::AShape::translate(Math::Vector3D vec) {
    this->_origin.x += vec.x;
    this->_origin.y += vec.y;
    this->_origin.z += vec.z;
}

