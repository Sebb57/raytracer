/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** BVH
*/

#include "RayTracer/BVH.hpp"
#include "RayTracer/IShape.hpp"
#include <algorithm>

std::unique_ptr<RayTracer::BVH::Node> RayTracer::BVH::buildNode(std::vector<Primitive>& primitives, std::size_t begin, std::size_t end)
{
    if (begin >= end)
        return nullptr;

    auto node = std::make_unique<Node>();
    AABB bounds = primitives[begin].box;

    for (std::size_t i = begin + 1; i < end; i++)
        bounds = AABB::surroundingBox(bounds, primitives[i].box);
    node->box = bounds;

    const std::size_t count = end - begin;

    if (count <= this->LEAF_SIZE) {
        node->primitives.insert(node->primitives.end(), primitives.begin() + begin, primitives.begin() + end);
        return node;
    }

    const Math::Point3D centerMin = bounds.min;
    const Math::Point3D centerMax = bounds.max;
    const Math::Vector3D extents(
        centerMax.x - centerMin.x,
        centerMax.y - centerMin.y,
        centerMax.z - centerMin.z
    );
    int axis = 0;

    if (extents.y > extents.x)
        axis = 1;
    if ((axis == 0 && extents.z > extents.x) || (axis == 1 && extents.z > extents.y))
        axis = 2;

    const std::size_t middle = begin + count / 2;
    std::nth_element(
        primitives.begin() + begin,
        primitives.begin() + middle,
        primitives.begin() + end,
        [axis](const Primitive& left, const Primitive& right) {
            const Math::Point3D leftCenter = left.box.center();
            const Math::Point3D rightCenter = right.box.center();

            if (axis == 0)
                return leftCenter.x < rightCenter.x;
            if (axis == 1)
                return leftCenter.y < rightCenter.y;
            return leftCenter.z < rightCenter.z;
        }
    );

    node->left = buildNode(primitives, begin, middle);
    node->right = buildNode(primitives, middle, end);

    if (!node->left || !node->right)
        throw InvalidSplit();
    return node;
}

void RayTracer::BVH::build(const std::vector<IShape*>& shapes)
{
    std::vector<Primitive> primitives;

    primitives.reserve(shapes.size());
    for (IShape* shape : shapes) {
        const std::optional<AABB> box = shape->boundingBox();

        if (box.has_value())
            primitives.push_back(Primitive{shape, *box});
    }

    if (primitives.empty()) {
        this->_root.reset();
        return;
    }
    this->_root = this->buildNode(primitives, 0, primitives.size());
}

bool RayTracer::BVH::hitNode(const Node* node, const Ray& ray, double tMin, double& tMax, HitRecord& closestHit) const
{
    if (!node || !node->box.hits(ray, tMin, tMax))
        return false;

    bool hitSomething = false;

    if (node->isLeaf()) {
        for (const Primitive& primitive : node->primitives) {
            HitRecord rec;

            if (primitive.shape->hits(ray, tMin, tMax, rec)) {
                tMax = rec.t;
                closestHit = rec;
                hitSomething = true;
            }
        }
        return hitSomething;
    }

    const bool hitLeft = this->hitNode(node->left.get(), ray, tMin, tMax, closestHit);
    const bool hitRight = this->hitNode(node->right.get(), ray, tMin, tMax, closestHit);

    return hitLeft || hitRight;
}

bool RayTracer::BVH::hits(const Ray& ray, double tMin, double tMax, HitRecord& closestHit) const
{
    if (!this->_root)
        return false;
    return this->hitNode(this->_root.get(), ray, tMin, tMax, closestHit);
}
