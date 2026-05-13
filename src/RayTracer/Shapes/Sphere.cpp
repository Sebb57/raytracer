/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Sphere.cpp
*/

#include "RayTracer/Sphere.hpp"
#include "RayTracer/ShapeParameters.hpp"
#include "constants.hpp"
#include "Utils.hpp"
#include <cmath>

static void makeBasisFromUp(
    const Math::Vector3D& up,
    Math::Vector3D& axisX,
    Math::Vector3D& axisY,
    Math::Vector3D& axisZ
)
{
    axisY = up.normalize();
    if (axisY.length() < 1e-9)
        axisY = Math::Vector3D(0, 1, 0);
    Math::Vector3D helper = (std::abs(axisY.x) > 0.9) ? Math::Vector3D(0, 1, 0) : Math::Vector3D(1, 0, 0);
    axisZ = Math::Vector3D::cross(axisY, helper);
    if (axisZ.length() < 1e-9)
        axisZ = Math::Vector3D::cross(axisY, Math::Vector3D(0, 0, 1));
    axisZ = axisZ.normalize();
    axisX = Math::Vector3D::cross(axisZ, axisY).normalize();
}

RayTracer::Sphere::Sphere(Math::Point3D origin, const RayTracer::Color& color, double radius)
    : AShape(origin, color, Math::Vector3D(1, 0, 0), Math::Vector3D(radius, radius, radius))
{}

RayTracer::Sphere::Sphere(Math::Point3D origin, const RayTracer::Color& color, Math::Vector3D scale, Math::Vector3D direction)
    : AShape(origin, color, direction.normalize(), scale)
{}

bool RayTracer::Sphere::hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const
{
    Math::Vector3D axisX, axisY, axisZ;
    makeBasisFromUp(this->_direction, axisX, axisY, axisZ);

    Math::Vector3D oc = ray.origin - this->_origin;
    auto toLocal = [&](const Math::Vector3D& v) {
        return Math::Vector3D(axisX.dot(v), axisY.dot(v), axisZ.dot(v));
    };
    auto toWorld = [&](const Math::Vector3D& v) {
        return axisX * v.x + axisY * v.y + axisZ * v.z;
    };

    Math::Vector3D ocLocal = toLocal(oc);
    Math::Vector3D dLocal = toLocal(ray.direction);

    Math::Vector3D o(ocLocal.x / this->_scale.x, ocLocal.y / this->_scale.y, ocLocal.z / this->_scale.z);
    Math::Vector3D d(dLocal.x / this->_scale.x, dLocal.y / this->_scale.y, dLocal.z / this->_scale.z);

    double a = d.dot(d);
    double b = 2.0 * o.dot(d);
    double c = o.dot(o) - 1.0;

    double discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0)
        return false;

    double sqrtD = std::sqrt(discriminant);

    double t = (-b - sqrtD) / (2.0 * a);
    if (t < tMin)
        t = (-b + sqrtD) / (2.0 * a);
    if (t < tMin || t > tMax)
        return false;

    Math::Vector3D hitLocal = o + d * t;

    rec.t = t;

    Math::Vector3D hitUnscaled(
        hitLocal.x * this->_scale.x,
        hitLocal.y * this->_scale.y,
        hitLocal.z * this->_scale.z
    );
    rec.point = this->_origin + toWorld(hitUnscaled);

    Math::Vector3D normal = {
        hitLocal.x / this->_scale.x,
        hitLocal.y / this->_scale.y,
        hitLocal.z / this->_scale.z
    };

    rec.normal = toWorld(normal).normalize();
    rec.color = this->_color;

    Math::Vector3D uvNormal = rec.normal.normalize();
    rec.u = 0.5 + std::atan2(uvNormal.z, uvNormal.x) / (2.0 * std::numbers::pi_v<double>);
    rec.v = 0.5 - std::asin(std::clamp(uvNormal.y, -1.0, 1.0)) / std::numbers::pi_v<double>;
    return true;
}

std::optional<RayTracer::AABB> RayTracer::Sphere::boundingBox() const
{
    Math::Vector3D axisX, axisY, axisZ;
    makeBasisFromUp(this->_direction, axisX, axisY, axisZ);

    const double extentX = std::sqrt(
        (this->_scale.x * axisX.x) * (this->_scale.x * axisX.x) +
        (this->_scale.y * axisY.x) * (this->_scale.y * axisY.x) +
        (this->_scale.z * axisZ.x) * (this->_scale.z * axisZ.x)
    );
    const double extentY = std::sqrt(
        (this->_scale.x * axisX.y) * (this->_scale.x * axisX.y) +
        (this->_scale.y * axisY.y) * (this->_scale.y * axisY.y) +
        (this->_scale.z * axisZ.y) * (this->_scale.z * axisZ.y)
    );
    const double extentZ = std::sqrt(
        (this->_scale.x * axisX.z) * (this->_scale.x * axisX.z) +
        (this->_scale.y * axisY.z) * (this->_scale.y * axisY.z) +
        (this->_scale.z * axisZ.z) * (this->_scale.z * axisZ.z)
    );

    return AABB(
        Math::Point3D(this->_origin.x - extentX, this->_origin.y - extentY, this->_origin.z - extentZ),
        Math::Point3D(this->_origin.x + extentX, this->_origin.y + extentY, this->_origin.z + extentZ)
    );
}

extern "C" {
    std::size_t type()
    {
        return TYPE_SHAPE;
    }

    RayTracer::IShape *create(const RayTracer::ShapeParameters& parameters)
    {
        return new RayTracer::Sphere(parameters.origin, parameters.color, parameters.scale, parameters.direction);
    }
}
