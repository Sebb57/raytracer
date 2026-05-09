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

RayTracer::Torus::Torus(Math::Point3D origin, const RayTracer::Color& color, double radius, double width) : AShape(origin, color, Math::Vector3D(1,0,0)), _radius(radius), _width(width)
{}

bool RayTracer::Torus::hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const
{
    Math::Vector3D oc = ray.origin - this->_origin;
    Math::Vector3D dir  = ray.direction;

    double R = this->_radius;
    double r = this->_width;

    double O  = oc.dot(oc);
    double D  = dir.dot(dir);
    double OD = oc.dot(dir);

    double a = D * D;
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
    rec.normal = normal.normalize();
    return true;
}

std::optional<RayTracer::AABB> RayTracer::Torus::boundingBox() const
{
    const double extentXZ = this->_radius + this->_width;

    return AABB(
        Math::Point3D(this->_origin.x - extentXZ, this->_origin.y - this->_width, this->_origin.z - extentXZ),
        Math::Point3D(this->_origin.x + extentXZ, this->_origin.y + this->_width, this->_origin.z + extentXZ)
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
            parameters.radius,
            parameters.width
        );
    }
}
