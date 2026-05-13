/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Cone.cpp
*/

#include "constants.hpp"
#include "RayTracer/Cone.hpp"
#include "RayTracer/ShapeParameters.hpp"
#include <algorithm>
#include <cmath>
#include <limits>

bool RayTracer::Cone::hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const
{
    const double epsilon = 1e-6;
    const double radius = this->_scale.x;
    const double height = this->_scale.y;

    if (height <= 0.0 || radius <= 0.0)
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

    double angleValue = radius / height;
    angleValue *= angleValue;
    const double a = dir.x * dir.x + dir.z * dir.z - dir.y * dir.y * angleValue;
    const double b = 2 * (oc.x * dir.x + oc.z * dir.z - oc.y * dir.y * angleValue);
    const double c = oc.x * oc.x + oc.z * oc.z - oc.y * oc.y * angleValue;
    const double discriminant = b * b - 4 * a * c;

    bool hit = false;
    double closestT = tMax;
    HitRecord tempRec;

    if (discriminant >= 0 && std::abs(a) > epsilon) {
        const double sqrtDiscriminant = std::sqrt(discriminant);
        const double t0 = (-b - sqrtDiscriminant) / (2*a);
        const double t1 = (-b + sqrtDiscriminant) / (2*a);

        for (double t : {t0, t1}) {
            if (t <= std::max(tMin, epsilon) || t >= closestT)
                continue;

            Math::Point3D point = ray.at(t);
            const Math::Vector3D rel = point - this->_origin;
            const double localY = -rel.dot(axis);

            if (localY > 0.0 || localY < -height)
                continue;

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

    if (std::abs(dir.y) > epsilon) {
        const double tCap = (-height - oc.y) / dir.y;

        if (tCap > std::max(tMin, epsilon) && tCap < closestT) {
            Math::Point3D point = ray.at(tCap);
            const Math::Vector3D rel = point - this->_origin;
            const double dx = rel.dot(u);
            const double dz = rel.dot(v);

            if (dx * dx + dz * dz <= radius * radius) {
                closestT = tCap;
                hit = true;
                tempRec.t = tCap;
                tempRec.point = point;
                tempRec.normal = axis.normalize();
                if (tempRec.normal.dot(ray.direction) > 0.0)
                    tempRec.normal *= -1;
                tempRec.color = this->_color;
            }
        }
    }

    if (hit)
        rec = tempRec;
    rec.u = atan2(rec.point.z, rec.point.x) / (2 * M_PI) + 0.5;
    rec.v = rec.point.y / this->_scale.y;
    return hit;
}

std::optional<RayTracer::AABB> RayTracer::Cone::boundingBox() const
{
    const double epsilon = 1e-6;
    const double radius = this->_scale.x;
    const double height = this->_scale.y;
    Math::Vector3D axis = this->_direction.normalize();

    if (axis.length() < epsilon)
        axis = Math::Vector3D(0.0, -1.0, 0.0);

    const Math::Point3D baseCenter = this->_origin + axis * height;
    const double extentX = radius * std::sqrt(std::max(0.0, 1.0 - axis.x * axis.x));
    const double extentY = radius * std::sqrt(std::max(0.0, 1.0 - axis.y * axis.y));
    const double extentZ = radius * std::sqrt(std::max(0.0, 1.0 - axis.z * axis.z));

    return AABB(
        Math::Point3D(
            std::min(this->_origin.x, baseCenter.x - extentX),
            std::min(this->_origin.y, baseCenter.y - extentY),
            std::min(this->_origin.z, baseCenter.z - extentZ)
        ),
        Math::Point3D(
            std::max(this->_origin.x, baseCenter.x + extentX),
            std::max(this->_origin.y, baseCenter.y + extentY),
            std::max(this->_origin.z, baseCenter.z + extentZ)
        )
    );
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
            parameters.direction,
            parameters.scale
        );
    }
}
