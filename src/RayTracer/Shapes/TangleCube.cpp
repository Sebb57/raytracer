/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** TangleCube.cpp
*/

#include "constants.hpp"
#include "Math/Vector3D.hpp"
#include "RayTracer/Ray.hpp"
#include "RayTracer/ShapeParameters.hpp"
#include "RayTracer/TangleCube.hpp"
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
constexpr double TANGLECUBE_BOUND = 11.8;

bool hitsLocalBounds(const Math::Vector3D& origin, const Math::Vector3D& direction, double bound, double tMin, double tMax)
{
    double localMin = tMin;
    double localMax = tMax;

    auto clipAxis = [&](double o, double d, double minB, double maxB) -> bool {
        if (std::abs(d) < 1e-8)
            return o >= minB && o <= maxB;

        double invD = 1.0 / d;
        double t0 = (minB - o) * invD;
        double t1 = (maxB - o) * invD;

        if (t0 > t1) std::swap(t0, t1);

        localMin = std::max(localMin, t0);
        localMax = std::min(localMax, t1);

        return localMax >= localMin;
    };

    return clipAxis(origin.x, direction.x, -bound, bound) && 
           clipAxis(origin.y, direction.y, -bound, bound) && 
           clipAxis(origin.z, direction.z, -bound, bound);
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

bool RayTracer::TangleCube::hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const
{
    Math::Vector3D axis = this->_direction.normalize();
    if (axis.length() <= HIT_EPSILON)
        axis = Math::Vector3D(0.0, 1.0, 0.0);

    Math::Vector3D tmpUp = std::abs(axis.y) < 0.999 ? Math::Vector3D(0.0, 1.0, 0.0) : Math::Vector3D(1.0, 0.0, 0.0);
    Math::Vector3D u = Math::Vector3D::cross(tmpUp, axis).normalize();
    Math::Vector3D v = Math::Vector3D::cross(axis, u).normalize();

    const Math::Vector3D ocWorld = ray.origin - this->_origin;
    const Math::Vector3D dirWorld = ray.direction;

    const Math::Vector3D tmpOc(ocWorld.dot(u), ocWorld.dot(axis), ocWorld.dot(v));
    const Math::Vector3D tmpDir(dirWorld.dot(u), dirWorld.dot(axis), dirWorld.dot(v));
    const double sx = std::max(std::abs(this->_scale.x), 1e-8);
    const double sy = std::max(std::abs(this->_scale.y), 1e-8);
    const double sz = std::max(std::abs(this->_scale.z), 1e-8);
    const Math::Vector3D oc(tmpOc.x / sx, tmpOc.y / sy, tmpOc.z / sz);
    const Math::Vector3D dir(tmpDir.x / sx, tmpDir.y / sy, tmpDir.z / sz);
    const double bound = TANGLECUBE_BOUND * this->_scale.x;

    if (!hitsLocalBounds(oc, dir, bound, tMin, tMax))
        return false;

    double ox = oc.x;
    double oy = oc.y;
    double oz = oc.z;

    double dx = dir.x;
    double dy = dir.y;
    double dz = dir.z;

    double k = 11.8;
    double a = dx*dx*dx*dx + dy*dy*dy*dy +dz*dz*dz*dz;
    double b = 4.0 * (ox*dx*dx*dx + oy*dy*dy*dy + oz*dz*dz*dz);
    double c = 6.0 * (ox*ox*dx*dx + oy*oy*dy*dy + oz*oz*dz*dz) - 5.0 * (dx*dx + dy*dy + dz*dz);
    double d = 4.0 * (ox*ox*ox*dx +oy*oy*oy*dy +oz*oz*oz*dz) - 10.0 * (ox*dx + oy*dy + oz*dz);
    double e = ox*ox*ox*ox + oy*oy*oy*oy +oz*oz*oz*oz - 5.0 * (ox*ox + oy*oy + oz*oz) + k;

    if (std::abs(a) < HIT_EPSILON)
        return false;
    const std::optional<double> root = solveQuartic(b / a, c / a, d / a, e / a, tMin, tMax);

    if (!root.has_value())
        return false;
    const double t = *root;

    Math::Vector3D hitLocal = oc + dir * t;
    Math::Vector3D normal(
        4.0 * hitLocal.x * hitLocal.x * hitLocal.x - 10.0 * hitLocal.x,
        4.0 * hitLocal.y * hitLocal.y * hitLocal.y - 10.0 * hitLocal.y,
        4.0 * hitLocal.z * hitLocal.z * hitLocal.z - 10.0 * hitLocal.z
    );

    if (!std::isfinite(t) || normal.length() <= HIT_EPSILON)
        return false;

    rec.t = t;
    rec.color = this->_color;
    rec.point = ray.at(t);
    const Math::Vector3D normalWorld = (u * (normal.x)) + (axis * (normal.y)) + (v * (normal.z));
    rec.normal = normalWorld.normalize();
    if (rec.normal.dot(ray.direction) > 0.0)
        rec.normal *= -1;
    rec.u = atan2(rec.normal.z, rec.normal.x) / (2.0 * M_PI) + 0.5;
    rec.v = asin(rec.normal.y) / M_PI + 0.5;
    return true;
}

std::optional<RayTracer::AABB> RayTracer::TangleCube::boundingBox() const
{
    const double extent = TANGLECUBE_BOUND * std::max({std::abs(this->_scale.x), std::abs(this->_scale.y), std::abs(this->_scale.z)});

    return AABB(this->_origin - Math::Vector3D(extent, extent, extent), this->_origin + Math::Vector3D(extent, extent, extent));
}

extern "C" {
    std::size_t type()
    {
        return TYPE_SHAPE;
    }

    RayTracer::IShape *create(const RayTracer::ShapeParameters& parameters)
    {
        return new RayTracer::TangleCube(
            parameters.origin,
            parameters.color,
            parameters.direction,
            parameters.scale
        );
    }
}
