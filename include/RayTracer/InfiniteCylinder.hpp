/*
** EPITECH PROJECT, 2026
** Quentin
** File description:
** InfiniteCylinder
*/

#ifndef INFINITE_CYLINDER_HPP
    #define INFINITE_CYLINDER_HPP

    #include "RayTracer/AShape.hpp"
    #include "RayTracer/Ray.hpp"
    #include "RayTracer/Color.hpp"
    #include <optional>

    namespace RayTracer {
        class InfiniteCylinder : public AShape {

            public:
                InfiniteCylinder(Math::Point3D point, const RayTracer::Color& color, Math::Vector3D dir,Math::Vector3D scale) : AShape(point, color, dir.normalize(), scale) {};
                ~InfiniteCylinder(){};
                bool hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const override;
                std::optional<AABB> boundingBox() const override;
        };
        
    }

#endif
