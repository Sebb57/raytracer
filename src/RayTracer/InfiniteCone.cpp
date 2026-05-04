/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** InfiniteCone.cpp
*/

#include "constants.hpp"
#include "RayTracer/InfiniteCone.hpp"
#include "RayTracer/ShapeParameters.hpp"
#include <cmath>
#include <limits>

RayTracer::InfiniteCone::InfiniteCone(Math::Point3D origin, const RayTracer::Color& color, Math::Vector3D direction, double radius, double height)
    : AShape(origin, color, direction.length() < 1e-6 ? Math::Vector3D(0.0, -1.0, 0.0) : direction), _radius(radius), _height(height)
{}

bool RayTracer::InfiniteCone::hits(const Ray& ray, HitRecord& rec) const
{
    const double epsilon = 1e-6;

    if (this->_height <= 0.0 || this->_radius <= 0.0)
        return false;

    Math::Vector3D axis = this->_direction.normalize();
    if (axis.length() < epsilon)
        axis = Math::Vector3D(0.0, -1.0, 0.0);

    Math::Vector3D tmpUp = std::abs(axis.y) < 0.999 ? Math::Vector3D(0.0, 1.0, 0.0) : Math::Vector3D(1.0, 0.0, 0.0);
    Math::Vector3D u = Math::Vector3D::cross(tmpUp, axis).normalize();
    Math::Vector3D v = Math::Vector3D::cross(axis, u).normalize();

    const Math::Vector3D ocWorld = ray.origin - this->_origin;
    const Math::Vector3D dirWorld = ray.direction;

    const Math::Vector3D oc(ocWorld.dot(u), -ocWorld.dot(axis), ocWorld.dot(v));
    const Math::Vector3D dir(dirWorld.dot(u), -dirWorld.dot(axis), dirWorld.dot(v));

    const double angleValue = std::pow(this->_radius / this->_height, 2);
    const double a = std::pow(dir.x, 2) + std::pow(dir.z, 2) - std::pow(dir.y, 2) * angleValue;
    const double b = 2 * (oc.x * dir.x + oc.z * dir.z - oc.y * dir.y * angleValue);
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
            const Math::Vector3D rel = point - this->_origin;
            const double localY = -rel.dot(axis);
            const Math::Vector3D localPoint(rel.dot(u), localY, rel.dot(v));
            const Math::Vector3D localNormal(localPoint.x, -angleValue * localPoint.y, localPoint.z);
            Math::Vector3D normal = (u * localNormal.x) + (axis * (-localNormal.y)) + (v * localNormal.z);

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

    // const double capY = _origin.y - this->_height;
    // if (std::abs(ray.direction.y) > epsilon) {
    //     const double tCap = (capY - ray.origin.y) / ray.direction.y;

    //     if (tCap > epsilon && tCap < closestT) {
    //         Math::Point3D point = ray.at(tCap);
    //         const double dx = point.x - _origin.x;
    //         const double dz = point.z - _origin.z;

    //         if (std::pow(dx, 2) + std::pow(dz, 2) <= std::pow(this->_radius, 2)) {
    //             closestT = tCap;
    //             hit = true;
    //             tempRec.t = tCap;
    //             tempRec.point = point;
    //             tempRec.normal = Math::Vector3D(0, -1, 0);
    //             if (tempRec.normal.dot(ray.direction) > 0.0)
    //                 tempRec.normal *= -1;
    //             tempRec.color = this->_color;
    //         }
    //     }
    // }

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
        return new RayTracer::InfiniteCone(
            parameters.origin,
            parameters.color,
            parameters.direction,
            parameters.radius,
            parameters.height
        );
    }
}
