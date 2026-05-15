#include <random>
#include <thread>
#include "Math/Vector3D.hpp"
#include "RayTracer/Lights.hpp"

namespace {

std::atomic<bool> cameraMoved{false};

}

bool RayTracer::isCameraMoving()
{
    return cameraMoved.load(std::memory_order_relaxed);
}

void RayTracer::setCameraMoving(bool moved)
{
    cameraMoved.store(moved, std::memory_order_relaxed);
}

std::linear_congruential_engine<uint32_t, 1664525u, 1013904223u, 0> RayTracer::ALight::OptimizedRand() const
{
    const uint32_t seed = std::hash<std::thread::id>{}(std::this_thread::get_id());

    return std::linear_congruential_engine<uint32_t, 1664525u, 1013904223u, 0>(seed);
}

Math::Vector3D RayTracer::ALight::randomInSphere() const
{
    thread_local auto lce = OptimizedRand();
    const double invMax = 1.0 / lce.max();
    double x;
    double y;
    double z;

    do {
        x = static_cast<double>(lce()) * invMax * 2.0 - 1.0;
        y = static_cast<double>(lce()) * invMax * 2.0 - 1.0;
        z = static_cast<double>(lce()) * invMax * 2.0 - 1.0;
    } while (x * x + y * y + z * z > 1.0);

    return Math::Vector3D(x, y, z);
}
