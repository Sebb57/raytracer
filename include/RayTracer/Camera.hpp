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
#include "Graphics/IGraphic.hpp"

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
    bool viewMode;
    static constexpr double MOVE_STEP = 0.1;
    static constexpr double ROT_STEP = 2.0;
    
    bool A = false;
    bool E = false;

    bool Z = false;
    bool D = false;
    bool Q = false;
    bool S = false;

    bool Left = false;
    bool Right = false;
    bool Up = false;
    bool Down = false;

    bool Space = false;
    bool Shift = false;

    void updateOrientationVectors();

    public:
        Camera();
        Camera(Math::Point3D origin, Math::Vector3D rotation, double fov, double aspectRatio);

        Ray ray(double u, double v) const;
        void inputpressed(Event::Key key);
        void inputreleased(Event::Key key);
        bool iskeypressed() const {
            return A || E || Z || D || Q || S || Left || Right || Up || Down || Space || Shift;
        };
        void move();
};

}

#endif /* CAMERA_HPP_ */
