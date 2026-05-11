/*
** EPITECH PROJECT, 2026
** Quentin
** File description:
** Cylinder
*/

#ifndef CYLINDER_HPP
    #define CYLINDER_HPP

    #include "RayTracer/AShape.hpp"
    #include "RayTracer/Ray.hpp"
    #include "RayTracer/Color.hpp"
    #include <optional>

    namespace RayTracer {
        class Cylinder : public AShape {
            double _height;
            double _radius;

            public:
                Cylinder(Math::Point3D point, const RayTracer::Color& color, Math::Vector3D dir, double height, double radius);
                ~Cylinder(){};
                bool hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const override;
                std::optional<AABB> boundingBox() const override;
        };
        
    }

#endif
