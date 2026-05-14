/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Engine.cpp
*/

#include "Graphics/SFML.hpp"
#include "DynamicLibrary.hpp"
#include "RayTracer/Engine.hpp"
#include "Math.hpp"
#include "RayTracer/Lights.hpp"
#include "constants.hpp"
#include "RayTracer/ThreadPool.hpp"
#include "Parser.hpp"
#include <algorithm>
#include <atomic>
#include <shared_mutex>
#include <stdexcept>
#include <vector>

DynamicLibrary& RayTracer::Engine::loadShapeLibrary(const std::string& path)
{
    for (const auto& library : this->_shapeLibraries)
        if (library->getPath() == path)
            return *library;

    auto library = std::make_unique<DynamicLibrary>(path);

    if (!library->type)
        throw DynamicLibrary::FunctionLoadFailed("type");
    if (library->type() != TYPE_SHAPE)
        throw DynamicLibrary::NotShapeLibrary(path);
    this->_shapeLibraries.push_back(std::move(library));
    return *this->_shapeLibraries.back();
}

std::unique_ptr<RayTracer::IShape> RayTracer::Engine::instantiateShape(const std::string& path, const ShapeParameters& parameters)
{
    DynamicLibrary& library = this->loadShapeLibrary(path);
    ShapeFactory create = library.loadFunction<ShapeFactory>("create");

    return std::unique_ptr<IShape>(create(parameters));
}

void RayTracer::Engine::rebuildBVH()
{
    std::unique_lock<std::shared_mutex> lock(this->_sceneMutex);

    this->_boundedShapes.clear();
    this->_infiniteShapes.clear();
    this->_shapeTransformCounts.clear();
    this->_shapeTransformCounts.reserve(this->_shapes.size());

    for (const auto& shape : this->_shapes) {
        this->_shapeTransformCounts.push_back(shape->transformCount());
        if (shape->boundingBox().has_value())
            this->_boundedShapes.push_back(shape.get());
        else
            this->_infiniteShapes.push_back(shape.get());
    }
    this->_bvh.build(this->_boundedShapes);
}

void RayTracer::Engine::syncBVHTransforms()
{
    if (this->_shapeTransformCounts.size() != this->_shapes.size()) {
        this->rebuildBVH();
        return;
    }

    for (std::size_t i = 0; i < this->_shapes.size(); i++) {
        if (this->_shapeTransformCounts[i] != this->_shapes[i]->transformCount()) {
            this->rebuildBVH();
            return;
        }
    }
}

RayTracer::Engine::Engine()
{
    this->_graphic = std::make_unique<SFML>("Raytracer");

    Parser parser;
    Scene scene = parser.parseFile("config.config");

    this->_camera = std::move(scene.camera);

    for (const auto& shapeDef : scene.shapeDefs)
        this->_shapes.push_back(this->instantiateShape(shapeDef.path, shapeDef.params));

    this->_lights = std::move(scene.lights);
    this->rebuildBVH();
}

void RayTracer::Engine::start()
{
    this->syncBVHTransforms();

    int width = this->_graphic->getWidth();
    int height = this->_graphic->getHeight();

    if (width == 0 || height == 0)
        return;

    ThreadPool pool;
    double invWidth = width > 1 ? 1.0 / (width - 1) : 0.0;
    double invHeight = height > 1 ? 1.0 / (height - 1) : 0.0;
    std::vector<RayTracer::Color> colorsBuffer(width * height);
    std::atomic<int> nextTile = 0;
    int tilesX = (width + RENDER_TILE_SIZE - 1) * INV_RENDER_TILE_SIZE;
    int tilesY = (height + RENDER_TILE_SIZE - 1) * INV_RENDER_TILE_SIZE;
    int totalTiles = tilesX * tilesY;
    int workerCount = std::min(pool.size(), totalTiles);

    const auto renderTile = [this, width, height, invWidth, invHeight, tilesX, totalTiles, &colorsBuffer, &nextTile]() {
        std::shared_lock<std::shared_mutex> lock(this->_sceneMutex);

        while (true) {
            int tileIndex = nextTile.fetch_add(1, std::memory_order_relaxed);

            if (tileIndex >= totalTiles)
                break;

            int startX = (tileIndex % tilesX) * RENDER_TILE_SIZE;
            int startY = (tileIndex / tilesX) * RENDER_TILE_SIZE;
            int endX = std::min(startX + RENDER_TILE_SIZE, width);
            int endY = std::min(startY + RENDER_TILE_SIZE, height);

            for (int y = startY; y < endY; y++) {
                double v = y * invHeight;
                size_t offset = y * width;
                for (int x = startX; x < endX; x++) {
                    double u = x * invWidth;
                    RayTracer::Ray ray = this->_camera->ray(u, v);

                    colorsBuffer[offset + x] = ray.traceRay(this->_infiniteShapes, this->_bvh, this->_lights, RAYDEPTH);
                }
            }
        }
    };

    for (int i = 0; i < workerCount; i++)
        pool.enqueue(renderTile);
    pool.wait();

    for (int y = 0; y < height; y++) {
        size_t offset = y * width;
        for (int x = 0; x < width; x++)
            this->_graphic->drawPixel(x, y, colorsBuffer[x + offset]);
    }
}

void RayTracer::Engine::handleEvent(RayTracer::Event &event) {
    if (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::P)
        this->_graphic->savePPM("test");
    if (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::Left) {
        this->_cameraMoving = true;
        this->_camera->moveLeft();
    }
    if (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::Right) {
        this->_cameraMoving = true;
        this->_camera->moveRight();
    }
    if (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::Z) {
        this->_cameraMoving = true;
        this->_camera->moveForward();
    }
    if (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::S) {
        this->_cameraMoving = true;
        this->_camera->moveBackward();
    }
    if (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::Up) {
        this->_cameraMoving = true;
        this->_camera->moveUp();
    }
    if (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::Down) {
        this->_cameraMoving = true;
        this->_camera->moveDown();
    }
    if (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::V)
        this->_camera->switchViewMode();
}

void RayTracer::Engine::display()
{
    sf::Clock clock;
    const float frameTime = 1.0f / 60.0f;
    while (this->_graphic->isOpen()) {
        RayTracer::Event event;

        while (this->_graphic->pollEvent(event)) {
            if (event.type == RayTracer::Event::Type::Closed || (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::Escape)) {
                this->_graphic->close();
                break;
            }
            this->handleEvent(event);
        }
        if (clock.getElapsedTime().asSeconds() >= frameTime) {
            RayTracer::setCameraMoving(this->_cameraMoving);
            this->start();
            this->_graphic->clear();
            this->_graphic->drawRectangle({0, 0, static_cast<double>(this->_graphic->getWidth()), 100}, {200, 200, 200, 255});
            this->_graphic->drawRectangle({5, 5, 90, 90}, {255, 255, 255, 255});
            this->_graphic->drawSprite("assets/sphere.png", {10, 10, 80, 80});
            this->_graphic->drawText("Sphere", 5, 90, 10);
            this->_graphic->display();
            this->_cameraMoving = false;
            clock.restart();
        }
    }
}
