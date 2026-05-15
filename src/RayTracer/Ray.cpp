/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Ray.cpp
*/

#include "RayTracer/Ray.hpp"
#include "RayTracer/Color.hpp"
#include "RayTracer/IShape.hpp"
#include "RayTracer/Lights.hpp"
#include "Textures.hpp"
#include <cfloat>
#include <cmath>
#include <memory>
#include <string>
#include <vector>

namespace {

std::mutex textureCacheMutex;
std::unordered_map<std::string, std::shared_ptr<TextureData>> textureCache;
std::once_flag magickInitFlag;

bool hitScene(const RayTracer::Ray& ray, const std::vector<RayTracer::IShape*>& infiniteShapes,
    const RayTracer::BVH& bvh, double tMin, double tMax,RayTracer::HitRecord& closestHit)
{
    bool hitSomething = bvh.hits(ray, tMin, tMax, closestHit);
    double closestT = tMax;

    if (hitSomething)
        closestT = closestHit.t;

    for (RayTracer::IShape* shape : infiniteShapes) {
        RayTracer::HitRecord rec;

        if (shape->hits(ray, tMin, closestT, rec)) {
            closestT = rec.t;
            closestHit = rec;
            hitSomething = true;
        }
    }
    return hitSomething;
}

}

RayTracer::Ray::Ray(Math::Point3D origin, Math::Vector3D direction) : origin(origin), direction(direction.normalize())
{}

RayTracer::Color RayTracer::Ray::computeLights(const RayTracer::HitRecord &hit, const std::vector<RayTracer::IShape*> &infiniteShapes,
    const RayTracer::BVH& bvh, const std::vector<std::unique_ptr<RayTracer::ILight>> &lights)
{
    RayTracer::Color color;

    for (const auto &light : lights)
        color += light->compute(hit, infiniteShapes, bvh);
    return color;
}

bool RayTracer::Ray::refract(const Math::Vector3D& d, const Math::Vector3D& n, double ior, Math::Vector3D& refrDir)
{
    double dDotN = d.dot(n);
    double airIor = 1.0; //air ior, replace by constant
    double glassIor = ior;
    Math::Vector3D normal = n;

    if (dDotN > 0.0) {
        airIor = ior;
        glassIor = 1.0;
        normal.x = -n.x;
        normal.y = -n.y;
        normal.z = -n.z;
    } else {
        dDotN = -dDotN;
    }

    double eta = airIor / glassIor;
    double k = 1.0 - eta * eta * (1.0 - dDotN * dDotN);
    if (k < 0.0)
        return false;
    double factor = eta * dDotN - std::sqrt(k);
    refrDir.x = eta * d.x + factor * normal.x;
    refrDir.y = eta * d.y + factor * normal.y;
    refrDir.z = eta * d.z + factor * normal.z;
    return true;
}

RayTracer::Color RayTracer::Ray::computeSky()
{
    const Math::Vector3D& dir = this->direction;
    double t = 0.5 * (dir.y + 1.0);

    RayTracer::Color skyBottom(82, 205, 217, 255);
    RayTracer::Color skyTop(255, 255, 255, 255);

    RayTracer::Color result;
    result.r = ((1 - t) * skyBottom.r + t * skyTop.r);
    result.g = ((1 - t) * skyBottom.g + t * skyTop.g);
    result.b = ((1 - t) * skyBottom.b + t * skyTop.b);
    result.a = 255;
    return result;
}

RayTracer::Color RayTracer::Ray::computeMirror(const RayTracer::HitRecord& closest, const std::vector<RayTracer::IShape*>& infiniteShapes,
    const RayTracer::BVH& bvh, const std::vector<std::unique_ptr<RayTracer::ILight>> &lights, int depth)
{
    Math::Vector3D n = closest.normal.normalize();
    const Math::Vector3D& d = this->direction;
    Math::Vector3D reflDir = this->reflect(d, n);
    RayTracer::Ray reflRay(closest.point + n * 1e-4, reflDir);
    return reflRay.traceRay(infiniteShapes, bvh, lights, depth - 1);
}

RayTracer::Color RayTracer::Ray::computeGlass(const RayTracer::HitRecord& closest, const std::vector<RayTracer::IShape*>& infiniteShapes,
    const RayTracer::BVH& bvh, const std::vector<std::unique_ptr<RayTracer::ILight>> &lights, int depth)
{
    Math::Vector3D n = closest.normal.normalize();
    const Math::Vector3D& d = this->direction;
    bool outside = d.dot(n) < 0.0;
    Math::Vector3D bias = n * 1e-4;

    Math::Vector3D reflDir = this->reflect(d, n).normalize();
    Ray reflRay(outside ? closest.point + bias : closest.point - bias, reflDir);
    Color reflection = reflRay.traceRay(infiniteShapes, bvh, lights, depth - 1);

    Math::Vector3D refrDir;
    Color refraction(0, 0, 0, 255);
    if (this->refract(d, n, closest.color.material.ior, refrDir)) {
        Ray refrRay(outside ? closest.point - bias : closest.point + bias, refrDir);
        refraction = refrRay.traceRay(infiniteShapes, bvh, lights, depth - 1);
    }

    float cosi = std::fabs(d.dot(n));
    float ior = closest.color.material.ior;
    float R0 = (1.0f - ior) / (1.0f + ior);
    R0 *= R0;
    float fresnel = R0 + (1.0f - R0) * std::pow(1.0f - cosi, 5.0f);
    return Color(
        reflection.r * fresnel + refraction.r * (1.0 - fresnel),
        reflection.g * fresnel + refraction.g * (1.0 - fresnel),
        reflection.b * fresnel + refraction.b * (1.0 - fresnel),
        255
    );
}

RayTracer::Color RayTracer::Ray::computeCustom(const RayTracer::HitRecord& closest, const std::vector<RayTracer::IShape*>& infiniteShapes,
    const RayTracer::BVH& bvh, const std::vector<std::unique_ptr<RayTracer::ILight>> &lights, int depth)
{
    (void) depth;
    static TextureData textureData;
    const std::string& assetPath = closest.color.material.asset;

    if (assetPath.empty())
        return this->computeLights(closest, infiniteShapes, bvh, lights);

    std::shared_ptr<TextureData> texture = textureData.getCachedTexture(assetPath);

    if (!texture)
        return this->computeLights(closest, infiniteShapes, bvh, lights);

    HitRecord texturedHit = closest;
    texturedHit.color = textureData.sampleTexture(*texture, closest.u, closest.v);
    texturedHit.color.material = closest.color.material;
    return this->computeLights(texturedHit, infiniteShapes, bvh, lights);
}

RayTracer::Color RayTracer::Ray::traceRay(const std::vector<RayTracer::IShape*> &infiniteShapes, const RayTracer::BVH& bvh,
    const std::vector<std::unique_ptr<RayTracer::ILight>> &lights, int depth)
{
    if (depth <= 0)
        return RayTracer::Color(0, 0, 0, 255, RayTracer::PLAIN);
    RayTracer::HitRecord closest;
    bool hitSomething = hitScene(*this, infiniteShapes, bvh, 1e-6, DBL_MAX, closest);

    if (!hitSomething)
        return this->computeSky();

    if (closest.color.material.type == RayTracer::MIRROR)
        return this->computeMirror(closest, infiniteShapes, bvh, lights, depth);
    if (closest.color.material.type == RayTracer::GLASS)
        return this->computeGlass(closest, infiniteShapes, bvh, lights, depth);
    if (closest.color.material.type == RayTracer::CUSTOM)
        return this->computeCustom(closest, infiniteShapes, bvh, lights, depth);
    return this->computeLights(closest, infiniteShapes, bvh, lights);
}
