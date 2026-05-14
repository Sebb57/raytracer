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
#include <filesystem>
#include <shared_mutex>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace {

constexpr std::string_view PLUGIN_SHAPE_PREFIX = "libraytracer_shape_";
const std::filesystem::path PLUGINS_DIR = "plugins";

std::string shapeNameFromPluginPath(const std::filesystem::path& pluginPath)
{
    std::string pluginName = pluginPath.stem().string();

    if (pluginName.starts_with(PLUGIN_SHAPE_PREFIX))
        return pluginName.substr(PLUGIN_SHAPE_PREFIX.size());
    return pluginName;
}

}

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

void RayTracer::Engine::loadShapePreviews()
{
    std::vector<std::filesystem::path> pluginPaths;

    this->_shapePreviews.clear();
    if (!std::filesystem::exists(PLUGINS_DIR))
        return;
    for (const auto& entry : std::filesystem::directory_iterator(PLUGINS_DIR)) {
        if (!entry.is_regular_file() || entry.path().extension() != ".so")
            continue;
        pluginPaths.push_back(entry.path());
    }
    std::sort(pluginPaths.begin(), pluginPaths.end());
    for (const auto& pluginPath : pluginPaths) {
        try {
            DynamicLibrary library(pluginPath.string());

            if (library.type && library.type() == TYPE_SHAPE)
                this->_shapePreviews.emplace_back(shapeNameFromPluginPath(pluginPath));
        } catch (const DynamicLibrary::DynamicLibraryException&) {
            continue;
        }
    }
}

RayTracer::Engine::Engine()
{
    this->_graphic = std::make_unique<SFML>("Raytracer");
    this->loadShapePreviews();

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

void RayTracer::Engine::drawShapeBar()
{
    constexpr double shapeBarHeight = 100.0;
    constexpr double outerPadding = 5.0;
    constexpr double cardSize = 90.0;

    this->_graphic->drawRectangle({0, 0, static_cast<double>(this->_graphic->getWidth()), shapeBarHeight}, {200, 200, 200, 255});
    for (std::size_t i = 0; i < this->_shapePreviews.size(); i++) {
        const Rect cardRect = {
            outerPadding + (i * (cardSize + outerPadding)),
            outerPadding,
            cardSize,
            cardSize
        };

        this->_shapePreviews[i].draw(*this->_graphic, cardRect);
    }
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
            this->drawShapeBar();
            this->_graphic->display();
            this->_cameraMoving = false;
            clock.restart();
        }
    }
}
