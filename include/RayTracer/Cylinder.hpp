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

    namespace RayTracer {
        class Cylinder : public AShape {
            Math::Vector3D _direction;
            double _height;
            double _radius;

            public:
                Cylinder(Math::Point3D point, const RayTracer::Color& color, Math::Vector3D dir, double height, double radius);
                ~Cylinder(){};
                bool hits(const Ray& ray, HitRecord& rec) const override;
        };
        
    }

#endif