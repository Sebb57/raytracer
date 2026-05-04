/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Cone.cpp
*/

#include "constants.hpp"
#include "RayTracer/Cone.hpp"
#include "RayTracer/ShapeParameters.hpp"
#include <cmath>
#include <limits>

RayTracer::Cone::Cone(Math::Point3D origin, const RayTracer::Color& color, double radius, double height) : AShape(origin, color, Math::Vector3D(1,0,0)), _radius(radius), _height(height)
{}

bool RayTracer::Cone::hits(const Ray& ray, HitRecord& rec) const
{
    const double epsilon = 1e-6;

    if (this->_height <= 0.0 || this->_radius <= 0.0)
        return false;

    Math::Vector3D oc = ray.origin - this->_origin;
    const double angleValue = std::pow(this->_radius / this->_height, 2);
    const double a = std::pow(ray.direction.x, 2) + std::pow(ray.direction.z, 2) - std::pow(ray.direction.y, 2) * angleValue;
    const double b = 2 * (oc.x * ray.direction.x + oc.z * ray.direction.z - oc.y * ray.direction.y * angleValue);
    const double c = std::pow(oc.x, 2) + std::pow(oc.z, 2) - std::pow(oc.y, 2) * angleValue;
    const double discriminant = std::pow(b, 2) - 4 * a * c;

    bool hit = false;
    double closestT = std::numeric_limits<double>::max();
    HitRecord tempRec;

    if (discriminant >= 0 && std::abs(a) > epsilon) {
        const double sqrtDiscriminant = std::sqrt(discriminant);
        const double t0 = (-b - sqrtDiscriminant) / (2*a);
        const double t1 = (-b + sqrtDiscriminant) / (2*a);

        for (double t : {t0, t1}) {
            if (t <= epsilon || t >= closestT)
                continue;

            Math::Point3D point = ray.at(t);
            double localY = point.y - _origin.y;

            if (localY > 0.0 || localY < -this->_height)
                continue;

            Math::Vector3D localPoint = point - this->_origin;
            Math::Vector3D normal(localPoint.x, -angleValue * localPoint.y, localPoint.z);

            closestT = t;
            hit = true;
            tempRec.t = t;
            tempRec.point = point;
            tempRec.normal = normal.normalize();
            if (tempRec.normal.dot(ray.direction) > 0.0)
                tempRec.normal *= -1;
            tempRec.color = this->_color;
        }
    }

    const double capY = _origin.y - this->_height;
    if (std::abs(ray.direction.y) > epsilon) {
        const double tCap = (capY - ray.origin.y) / ray.direction.y;

        if (tCap > epsilon && tCap < closestT) {
            Math::Point3D point = ray.at(tCap);
            const double dx = point.x - _origin.x;
            const double dz = point.z - _origin.z;

            if (std::pow(dx, 2) + std::pow(dz, 2) <= std::pow(this->_radius, 2)) {
                closestT = tCap;
                hit = true;
                tempRec.t = tCap;
                tempRec.point = point;
                tempRec.normal = Math::Vector3D(0, -1, 0);
                if (tempRec.normal.dot(ray.direction) > 0.0)
                    tempRec.normal *= -1;
                tempRec.color = this->_color;
            }
        }
    }

    if (hit)
        rec = tempRec;
    return hit;
}

extern "C" {
    std::size_t type()
    {
        return TYPE_SHAPE;
    }

    RayTracer::IShape *create(const RayTracer::ShapeParameters& parameters)
    {
        return new RayTracer::Cone(
            parameters.origin,
            parameters.color,
            parameters.radius,
            parameters.height
        );
    }
}
