/*
** EPITECH PROJECT, 2026
** Quentin
** File description:
** Cylinder
*/
#include "RayTracer/Cylinder.hpp"
#include <cmath>

RayTracer::Cylinder::Cylinder(Math::Point3D point, const RayTracer::Color& color, Math::Vector3D dir, double height, double radius) : AShape(point, color), _direction(dir.normalize()), _height(height), _radius(radius) 
{
}
bool RayTracer::Cylinder::hits(const Ray& ray, HitRecord& rec) const
{
    bool hit = false;
    double closest = rec.t;

    Math::Vector3D oc = ray.origin - _origin;
    Math::Vector3D ca = _direction;

    Math::Vector3D d = ray.direction;

    // ---------------- SURFACE LATÉRALE ----------------
    Math::Vector3D d_perp = d - ca * d.dot(ca);
    Math::Vector3D oc_perp = oc - ca * oc.dot(ca);

    double a = d_perp.dot(d_perp);
    if (std::abs(a) > 1e-8)
    {
        double b = 2.0 * oc_perp.dot(d_perp);
        double c = oc_perp.dot(oc_perp) - _radius * _radius;

        double discr = b * b - 4.0 * a * c;

        if (discr >= 0)
        {
            double s = std::sqrt(discr);

            double t0 = (-b - s) / (2.0 * a);
            double t1 = (-b + s) / (2.0 * a);

            for (double t : {t0, t1})
            {
                if (t <= 0 || t >= closest)
                    continue;

                Math::Point3D p = ray.origin + ray.direction * t;

                double proj = (p - _origin).dot(ca);

                if (proj < -_height * 0.5 || proj > _height * 0.5)
                    continue;

                closest = t;
                rec.t = t;
                rec.point = p;

                Math::Point3D axisPoint = _origin + ca * proj;
                rec.normal = (p - axisPoint).normalize();

                rec.color = _color;
                hit = true;
            }
        }
    }

    // ---------------- CAPS ----------------
    for (int sign = -1; sign <= 1; sign += 2)
    {
        Math::Point3D capCenter = _origin + ca * (sign * _height * 0.5);

        double denom = d.dot(ca);
        if (std::abs(denom) < 1e-8)
            continue;

        double t = (capCenter - ray.origin).dot(ca) / denom;

        if (t <= 0 || t >= closest)
            continue;

        Math::Point3D p = ray.origin + ray.direction * t;

        Math::Vector3D v = p - capCenter;

        if (v.dot(v) > _radius * _radius)
            continue;

        closest = t;
        rec.t = t;
        rec.point = p;

        rec.normal = ca * sign;

        // 🔥 FIX IMPORTANT (évite cap invisible)
        if (rec.normal.dot(ray.direction) > 0)
            rec.normal = rec.normal * -1;

        rec.color = _color;
        hit = true;
    }

    return hit;
}