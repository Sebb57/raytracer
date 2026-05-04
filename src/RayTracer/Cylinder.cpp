/*
** EPITECH PROJECT, 2026
** Quentin
** File description:
** Cylinder
*/
#include "RayTracer/Cylinder.hpp"
#include "RayTracer/ShapeParameters.hpp"
#include "constants.hpp"
#include <cmath>
#include <optional>

RayTracer::Cylinder::Cylinder(Math::Point3D point, const RayTracer::Color& color, Math::Vector3D dir, double height, double radius) : AShape(point, color, dir.normalize()), _height(height), _radius(radius) 
{
}
bool RayTracer::Cylinder::hits(const Ray& ray, HitRecord& rec) const
{
    bool hit = false;
    double closest = std::numeric_limits<double>::max();

    Math::Vector3D ca = _direction.normalize();
    Math::Vector3D d = ray.direction;
    Math::Vector3D oc = ray.origin - _origin;

    HitRecord tempRec;

    Math::Vector3D d_perp = d - ca * d.dot(ca);
    Math::Vector3D oc_perp = oc - ca * oc.dot(ca);

    double a = d_perp.dot(d_perp);

    if (std::abs(a) > 1e-8)
    {
        double b = 2.0 * oc_perp.dot(d_perp);
        double c = oc_perp.dot(oc_perp) - _radius * _radius;
        double discr = b * b - 4.0 * a * c;

        if (discr >= 0.0)
        {
            double s = std::sqrt(discr);
            double t0 = (-b - s) / (2.0 * a);
            double t1 = (-b + s) / (2.0 * a);

            for (double t : {t0, t1})
            {
                if (t <= 1e-6 || t >= closest)
                    continue;

                Math::Point3D p = ray.origin + d * t;

                double proj = (p - _origin).dot(ca);
                if (proj < -_height * 0.5 || proj > _height * 0.5)
                    continue;

                closest = t;
                hit = true;

                tempRec.t = t;
                tempRec.point = p;
                Math::Vector3D hitVec = p - _origin;
                Math::Vector3D n = hitVec - ca * hitVec.dot(ca);
                tempRec.normal = n.normalize();

                tempRec.color = _color;
            }
        }
    }

    double denom = d.dot(ca);

    if (std::abs(denom) > 1e-8)
    {
        for (int sign = -1; sign <= 1; sign += 2)
        {
            Math::Point3D capCenter = _origin + ca * (sign * _height * 0.5);
            double t = (capCenter - ray.origin).dot(ca) / denom;

            if (t <= 1e-6 || t >= closest)
                continue;

            Math::Point3D p = ray.origin + d * t;
            Math::Vector3D v = p - capCenter;

            if (v.dot(v) > _radius * _radius)
                continue;

            closest = t;
            hit = true;

            tempRec.t = t;
            tempRec.point = p;

            tempRec.normal = ca * sign;

            tempRec.color = _color;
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
        return new RayTracer::Cylinder(
            parameters.origin,
            parameters.color,
            parameters.direction,
            parameters.height,
            parameters.radius
        );
    }
}
