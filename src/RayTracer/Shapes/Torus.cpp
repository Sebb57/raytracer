/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Torus.cpp
*/

#include "constants.hpp"
#include "Math/Vector3D.hpp"
#include "RayTracer/Ray.hpp"
#include "RayTracer/ShapeParameters.hpp"
#include "RayTracer/Torus.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <complex>
#include <optional>

namespace {
constexpr double HIT_EPSILON = 1e-6;
constexpr double ROOT_EPSILON = 1e-8;
constexpr double ROOT_RESIDUAL_EPSILON = 1e-6;
constexpr double ROOT_ITERATION_EPSILON = 1e-12;
constexpr int MAX_ROOT_ITERATIONS = 128;
constexpr double TAU = 6.28;

bool hitsLocalBounds(const Math::Vector3D& origin, const Math::Vector3D& direction, double minorRadius, double majorRadius, double tMin, double tMax)
{
    double localMin = tMin;
    double localMax = tMax;

    const auto clipAxis = [&localMin, &localMax](double axisOrigin, double axisDirection, double minValue, double maxValue) {
        if (std::abs(axisDirection) < HIT_EPSILON)
            return axisOrigin >= minValue && axisOrigin <= maxValue;

        const double invDirection = 1.0 / axisDirection;
        double t0 = (minValue - axisOrigin) * invDirection;
        double t1 = (maxValue - axisOrigin) * invDirection;

        if (invDirection < 0.0)
            std::swap(t0, t1);
        localMin = std::max(localMin, t0);
        localMax = std::min(localMax, t1);
        return localMax > localMin;
    };

    const double radialExtent = majorRadius + minorRadius;

    if (!clipAxis(origin.x, direction.x, -radialExtent, radialExtent))
        return false;
    if (!clipAxis(origin.y, direction.y, -minorRadius, minorRadius))
        return false;
    if (!clipAxis(origin.z, direction.z, -radialExtent, radialExtent))
        return false;
    return true;
}

std::complex<double> evaluateQuartic(const std::complex<double>& x, double b, double c, double d, double e)
{
    return ((((x + b) * x + c) * x + d) * x + e);
}

double evaluateQuartic(double x, double b, double c, double d, double e)
{
    return ((((x + b) * x + c) * x + d) * x + e);
}

std::optional<double> solveQuartic(double b, double c, double d, double e, double tMin, double tMax)
{
    using Complex = std::complex<double>;

    const double radius = 1.0 + std::max({std::abs(b), std::abs(c), std::abs(d), std::abs(e)});
    std::array<Complex, 4> roots = {
        std::polar(radius, 0.17),
        std::polar(radius, 0.17 + TAU * 0.25),
        std::polar(radius, 0.17 + TAU * 0.50),
        std::polar(radius, 0.17 + TAU * 0.75)
    };

    for (int iteration = 0; iteration < MAX_ROOT_ITERATIONS; iteration++) {
        double maxDelta = 0.0;

        for (std::size_t i = 0; i < roots.size(); i++) {
            Complex denominator(1.0, 0.0);

            for (std::size_t j = 0; j < roots.size(); j++) {
                if (i == j)
                    continue;
                denominator *= (roots[i] - roots[j]);
            }
            if (std::abs(denominator) < ROOT_ITERATION_EPSILON)
                continue;

            const Complex delta = evaluateQuartic(roots[i], b, c, d, e) / denominator;
            roots[i] -= delta;
            maxDelta = std::max(maxDelta, std::abs(delta));
        }
        if (maxDelta < ROOT_ITERATION_EPSILON)
            break;
    }

    std::optional<double> bestRoot;

    for (const Complex& root : roots) {
        if (std::abs(root.imag()) > ROOT_EPSILON)
            continue;

        const double candidate = root.real();
        const double residual = std::abs(evaluateQuartic(candidate, b, c, d, e));

        if (!std::isfinite(candidate) || candidate < tMin || candidate > tMax || residual > ROOT_RESIDUAL_EPSILON)
            continue;
        if (!bestRoot || candidate < *bestRoot)
            bestRoot = candidate;
    }
    return bestRoot;
}
}

bool RayTracer::Torus::hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const
{
    Math::Vector3D axis = this->_direction.normalize();
    if (axis.length() <= HIT_EPSILON)
        axis = Math::Vector3D(0.0, 1.0, 0.0);

    Math::Vector3D tmpUp = std::abs(axis.y) < 0.999 ? Math::Vector3D(0.0, 1.0, 0.0) : Math::Vector3D(1.0, 0.0, 0.0);
    Math::Vector3D u = Math::Vector3D::cross(tmpUp, axis).normalize();
    Math::Vector3D v = Math::Vector3D::cross(axis, u).normalize();

    const Math::Vector3D ocWorld = ray.origin - this->_origin;
    const Math::Vector3D dirWorld = ray.direction;

    const Math::Vector3D oc(ocWorld.dot(u), ocWorld.dot(axis), ocWorld.dot(v));
    const Math::Vector3D dir(dirWorld.dot(u), dirWorld.dot(axis), dirWorld.dot(v));

    const double R = this->_scale.x;
    const double r = this->_scale.y;

    if (R <= HIT_EPSILON || r <= HIT_EPSILON)
        return false;

    if (!hitsLocalBounds(oc, dir, r, R, std::max(tMin, HIT_EPSILON), tMax))
        return false;

    double O  = oc.dot(oc);
    double D  = dir.dot(dir);
    double OD = oc.dot(dir);

    double a = D * D;
    if (std::abs(a) < HIT_EPSILON)
        return false;
    double b = 4.0 * D * OD;
    double c = 2.0 * D * (O - r*r + R*R) + 4.0 * OD * OD - 4.0 * R*R * (dir.x*dir.x + dir.z*dir.z);
    double d = 4.0 * OD * (O - r*r + R*R) - 8.0 * R*R * (oc.x*dir.x + oc.z*dir.z);
    double e = (O - r*r + R*R) * (O - r*r + R*R) - 4.0 * R*R * (oc.x*oc.x + oc.z*oc.z);

    const std::optional<double> root = solveQuartic(b / a, c / a, d / a, e / a, std::max(tMin, HIT_EPSILON), tMax);

    if (!root.has_value())
        return false;
    const double t = *root;

    Math::Vector3D hitLocal = oc + dir * t;
    double sum = hitLocal.x*hitLocal.x + hitLocal.y*hitLocal.y + hitLocal.z*hitLocal.z;
    double param = sum + R*R - r*r;

    Math::Vector3D normal(
        4.0 * hitLocal.x * param - 8.0 * R*R * hitLocal.x,
        4.0 * hitLocal.y * param,
        4.0 * hitLocal.z * param - 8.0 * R*R * hitLocal.z
    );

    if (!std::isfinite(t) || normal.length() <= HIT_EPSILON)
        return false;

    rec.t = t;
    rec.color = this->_color;
    rec.point = ray.at(t);
    const Math::Vector3D normalWorld = (u * normal.x) + (axis * normal.y) + (v * normal.z);
    rec.normal = normalWorld.normalize();
    if (rec.normal.dot(ray.direction) > 0.0)
        rec.normal *= -1;
    rec.u = atan2(rec.point.z, rec.point.x) / (2 * M_PI) + 0.5;
    double radDist = std::sqrt((rec.point.x * rec.point.x) + (rec.point.y + rec.point.y));
    double theta = atan2(rec.point.y, radDist - this->_scale.x);
    rec.v = theta / (2 * M_PI) + 0.5;
    return true;
}

std::optional<RayTracer::AABB> RayTracer::Torus::boundingBox() const
{
    Math::Vector3D axis = this->_direction.normalize();
    if (axis.length() <= HIT_EPSILON)
        axis = Math::Vector3D(0.0, 1.0, 0.0);

    const double R = this->_scale.x;
    const double r = this->_scale.y;
    const double extentX = R * std::sqrt(std::max(0.0, 1.0 - axis.x * axis.x)) + r;
    const double extentY = R * std::sqrt(std::max(0.0, 1.0 - axis.y * axis.y)) + r;
    const double extentZ = R * std::sqrt(std::max(0.0, 1.0 - axis.z * axis.z)) + r;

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
        return new RayTracer::Torus(
            parameters.origin,
            parameters.color,
            parameters.direction,
            parameters.scale
        );
    }
}
