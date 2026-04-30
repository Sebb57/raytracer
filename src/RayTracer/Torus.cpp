/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Torus.cpp
*/

#include "RayTracer/Torus.hpp"
#include <cmath>
#include <cstdlib>
#include <limits>
#include <utility>
#include "RayTracer/Ray.hpp"
#include "Math/Vector3D.hpp"

namespace {
struct vec2 {
    float x, y;
    vec2() : x(0), y(0) {}
    vec2(float _x, float _y) : x(_x), y(_y) {}
};

// optional helpers
vec2 operator+(const vec2& a, const vec2& b) { return vec2(a.x + b.x, a.y + b.y); }
vec2 operator-(const vec2& a, const vec2& b) { return vec2(a.x - b.x, a.y - b.y); }

float better(float a, float b, bool i) {
    if (0.001f < b && b < fabs(a)) a = b * (i ? -1.f : 1.f);
    return a;
}

float cbrt_real(float a) {
    return (a < 0.f ? -1.f : 1.f) * exp(log(fabs(a)) / 3.f);
}

vec2 cbrt_complex(vec2 v) {
    float r = sqrt(v.x * v.x + v.y * v.y);
    r = exp(log(r) / 3.f);

    float theta = atan2(v.y, v.x) / 3.f;

    return vec2(cos(theta) * r, sin(theta) * r);
}

float cubic(float b, float c, float d) {
    float p = -b / 3.f;
    float q = p*p*p + b*c/6.f - 0.5f*d;
    float r = c / 3.f;
    float s = r - p*p;
    float u = q*q + s*s*s;

    if (u < 0.f) {
        vec2 t(0.f, sqrt(-u));
        vec2 Q(q, 0.f);

        vec2 a = cbrt_complex(Q + t);
        vec2 b = cbrt_complex(Q - t);

        return (a.x + b.x) + p;
    } else {
        float t = sqrt(u);
        return cbrt_real(q + t) + cbrt_real(q - t) + p;
    }
}

float quartic (float b, float c, float d, float e) {
    //https://en.wikipedia.org/wiki/Quartic_function#Ferrari.27s_solution
    float p = c - 3.*b*b/8.;
    float q = 0.125*b*b*b - 0.5*b*c + d;
    float r = (-3.*b*b*b*b + 256.*e - 64.*b*d + 16.*b*b*c)/256.;
    float m = cubic(p, 0.25*p*p - r, -0.125*q*q);
    float A = -0.25*b;
    float B = 0.5*sqrt(2.*m);
    float C = -2.*p - 2.*m;
    float D = -sqrt(2.)*q/sqrt(m);
    float x = 10.;
    x = better (x, A + B + 0.5*sqrt(C + D),true);
    x = better (x, A + B - 0.5*sqrt(C + D),false);
    x = better (x, A - B + 0.5*sqrt(C - D),true);
    x = better (x, A - B - 0.5*sqrt(C - D),false);
    return x;
}
}

RayTracer::Torus::Torus(Math::Point3D origin, const RayTracer::Color& color, double radius, double width) : AShape(origin, color), _radius(radius), _width(width)
{}

bool RayTracer::Torus::hits(const Ray& ray, HitRecord& rec) const
{
    Math::Vector3D oc = ray.origin - this->_origin;
    Math::Vector3D dir  = ray.direction;

    double R = _radius;
    double r = _width;

    double O  = oc.dot(oc);
    double D  = dir.dot(dir);
    double OD = oc.dot(dir);

    double a = D * D;
    double b = 4.0 * D * OD;
    double c = 2.0 * D * (O - r*r + R*R) + 4.0 * OD * OD - 4.0 * R*R * (dir.x*dir.x + dir.z*dir.z);
    double d = 4.0 * OD * (O - r*r + R*R) - 8.0 * R*R * (oc.x*dir.x + oc.z*dir.z);
    double e = (O - r*r + R*R) * (O - r*r + R*R) - 4.0 * R*R * (oc.x*oc.x + oc.z*oc.z);

    double t = quartic(b / a, c / a, d / a, e / a);

    if (t < 0)
        return false;
    rec.t = t;
    rec.color = this->_color;

    Math::Vector3D hitLocal = oc + dir * t;
    double sum = hitLocal.x*hitLocal.x + hitLocal.y*hitLocal.y + hitLocal.z*hitLocal.z;
    double param = sum + R*R - r*r;

    Math::Vector3D normal(
        4.0 * hitLocal.x * param - 8.0 * R*R * hitLocal.x,
        4.0 * hitLocal.y * param,
        4.0 * hitLocal.z * param - 8.0 * R*R * hitLocal.z
    );
    rec.point = Math::Point3D(
        this->_origin.x + hitLocal.x,
        this->_origin.y + hitLocal.y,
        this->_origin.z + hitLocal.z
    );
    rec.normal = normal.normalize();
    return true;
}
