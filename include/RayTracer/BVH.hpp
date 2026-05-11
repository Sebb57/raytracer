/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** BVH
*/

#pragma once
#ifndef BVH_HPP_
    #define BVH_HPP_

#include "RayTracer/AABB.hpp"
#include <memory>
#include <stdexcept>
#include <vector>

namespace RayTracer {

class IShape;
class Ray;
struct HitRecord;

class BVH {
    struct Primitive {
        IShape* shape = nullptr;
        AABB box;
    };

    struct Node {
        AABB box;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        std::vector<Primitive> primitives;

        bool isLeaf() const { return !left && !right; }
    };

    std::unique_ptr<Node> _root;
    static constexpr std::size_t LEAF_SIZE = 2;

    std::unique_ptr<Node> buildNode(std::vector<Primitive>& primitives, std::size_t begin, std::size_t end);
    bool hitNode(const Node* node, const Ray& ray, double tMin, double& tMax, HitRecord& closestHit) const;

    public:
        BVH() = default;

        void build(const std::vector<IShape*>& shapes);
        bool empty() const { return !_root; }
        bool hits(const Ray& ray, double tMin, double tMax, HitRecord& closestHit) const;

        class Exception : public std::runtime_error {
            public:
                explicit Exception(const std::string& message) : std::runtime_error(message) {}
        };

        class InvalidSplit : public Exception {
            public:
                InvalidSplit() : Exception("Invalid BVH split") {}
        };
};

}

#endif /* BVH_HPP_ */
