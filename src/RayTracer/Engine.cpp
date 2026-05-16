/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Engine.cpp
*/

#include "constants.hpp"
#include "DynamicLibrary.hpp"
#include "Graphics/SFML.hpp"
#include "Math.hpp"
#include "Parser.hpp"
#include "RayTracer/Engine.hpp"
#include "RayTracer/Lights.hpp"
#include "RayTracer/ThreadPool.hpp"
#include "Utils.hpp"
#include <algorithm>
#include <atomic>
#include <cctype>
#include <filesystem>
#include <iostream>
#include <shared_mutex>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace {

constexpr std::string_view PLUGIN_SHAPE_PREFIX = "libraytracer_shape_";
const std::filesystem::path PLUGINS_DIR = "plugins";
constexpr double SHAPE_BAR_OUTER_PADDING = 5;
constexpr double SHAPE_PREVIEW_SIZE = 90;
constexpr double SHAPE_BAR_SCROLL_STEP = 30;
constexpr double SCENE_SHAPES_BAR_WIDTH = 170;
constexpr double SCENE_SHAPES_BAR_SCROLL_STEP = 24;
constexpr double SCENE_SHAPES_BAR_TEXT_OFFSET_X = 10;
constexpr double SCENE_SHAPES_BAR_TEXT_OFFSET_Y = 10;
constexpr double SCENE_SHAPES_BAR_ENTRY_HEIGHT = 24;

std::string shapeNameFromPluginPath(const std::filesystem::path& pluginPath)
{
    std::string pluginName = pluginPath.stem().string();

    if (pluginName.starts_with(PLUGIN_SHAPE_PREFIX))
        return pluginName.substr(PLUGIN_SHAPE_PREFIX.size());
    return pluginName;
}

std::string buildShapeLabel(const std::string& shapeName)
{
    if (shapeName.empty())
        return shapeName;

    std::string label = shapeName;
    bool capitalizeNext = true;

    std::replace(label.begin(), label.end(), '_', ' ');
    for (char& character : label) {
        if (capitalizeNext && character != ' ')
            character = static_cast<char>(std::toupper(static_cast<unsigned char>(character)));
        capitalizeNext = (character == ' ');
    }
    return label;
}

}

double shapeBarContentWidth(std::size_t shapeCount)
{
    if (shapeCount == 0)
        return 0;
    return SHAPE_BAR_OUTER_PADDING + (shapeCount * SHAPE_PREVIEW_SIZE) + ((shapeCount - 1) * SHAPE_BAR_OUTER_PADDING) + SHAPE_BAR_OUTER_PADDING;
}

RayTracer::Rect shapePreviewRectFromIndex(std::size_t index, double scrollOffset)
{
    return {
        SHAPE_BAR_OUTER_PADDING + (index * (SHAPE_PREVIEW_SIZE + SHAPE_BAR_OUTER_PADDING)) - scrollOffset,
        SHAPE_BAR_OUTER_PADDING,
        SHAPE_PREVIEW_SIZE,
        SHAPE_PREVIEW_SIZE
    };
}

double sceneShapesBarContentHeight(std::size_t shapeCount)
{
    if (shapeCount == 0)
        return 0;
    return SCENE_SHAPES_BAR_TEXT_OFFSET_Y + (shapeCount * SCENE_SHAPES_BAR_ENTRY_HEIGHT);
}

RayTracer::Rect sceneShapeLabelRectFromIndex(unsigned int screenWidth, std::size_t index, double scrollOffset)
{
    return {
        screenWidth - SCENE_SHAPES_BAR_WIDTH + SCENE_SHAPES_BAR_TEXT_OFFSET_X,
        SHAPE_BAR_HEIGHT + SCENE_SHAPES_BAR_TEXT_OFFSET_Y + (index * SCENE_SHAPES_BAR_ENTRY_HEIGHT) - scrollOffset,
        SCENE_SHAPES_BAR_WIDTH - (SCENE_SHAPES_BAR_TEXT_OFFSET_X * 2),
        SCENE_SHAPES_BAR_ENTRY_HEIGHT
    };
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

void RayTracer::Engine::addShape(const std::string& path, const ShapeParameters& parameters)
{
    this->_shapes.push_back(std::move(this->instantiateShape(path, parameters)));
    this->_sceneShapeLabels.push_back(this->buildSceneShapeLabel(path));
}

std::string RayTracer::Engine::buildSceneShapeLabel(const std::string& path) const
{
    const std::string baseLabel = buildShapeLabel(shapeNameFromPluginPath(path));
    std::size_t duplicateCount = 0;

    for (const auto& label : this->_sceneShapeLabels)
        if (label == baseLabel || label.starts_with(baseLabel + " ("))
            duplicateCount++;
    if (duplicateCount == 0)
        return baseLabel;
    return baseLabel + " (" + std::to_string(duplicateCount) + ")";
}

void RayTracer::Engine::deleteSelectedSceneShape()
{
    if (this->_selectedSceneShapeIndex >= this->_shapes.size())
        return;

    this->_shapes.erase(this->_shapes.begin() + this->_selectedSceneShapeIndex);
    this->_sceneShapeLabels.erase(this->_sceneShapeLabels.begin() + this->_selectedSceneShapeIndex);
    if (this->_selectedSceneShapeIndex >= this->_shapes.size())
        this->_selectedSceneShapeIndex = this->_shapes.empty() ? -1 : this->_shapes.size() - 1;

    const double visibleHeight = this->_graphic->getHeight() - SHAPE_BAR_HEIGHT;
    const double maxOffset = std::max(0.0, sceneShapesBarContentHeight(this->_sceneShapeLabels.size()) - visibleHeight);

    this->_sceneShapesBarScrollOffset = std::clamp(this->_sceneShapesBarScrollOffset, 0.0, maxOffset);
    this->rebuildBVH();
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
    this->_shapePreviewPluginPaths.clear();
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

            if (library.type && library.type() == TYPE_SHAPE) {
                this->_shapePreviews.emplace_back(shapeNameFromPluginPath(pluginPath));
                this->_shapePreviewPluginPaths.push_back(pluginPath.string());
            }
        } catch (const DynamicLibrary::DynamicLibraryException&) {
            continue;
        }
    }
}

RayTracer::Engine::Engine(const std::string& configPath)
{
    this->_graphic = std::make_unique<SFML>("Raytracer");
    this->_graphic->setRenderRightPadding(SCENE_SHAPES_BAR_WIDTH);
    this->loadShapePreviews();

    Parser parser;
    Scene scene = parser.parseFile(configPath);

    this->_camera = std::move(scene.camera);

    for (const auto& shapeDef : scene.shapeDefs)
        this->addShape(shapeDef.path, shapeDef.params);

    this->_lights = std::move(scene.lights);
    this->rebuildBVH();
}

void RayTracer::Engine::start()
{
    this->syncBVHTransforms();

    int width = this->_graphic->getRenderWidth();
    int height = this->_graphic->getRenderHeight();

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

void RayTracer::Engine::scrollShapeBar(double delta)
{
    const double maxOffset = std::max(0.0, shapeBarContentWidth(this->_shapePreviews.size()) - this->_graphic->getWidth());

    this->_shapeBarScrollOffset -= delta * SHAPE_BAR_SCROLL_STEP;
    this->_shapeBarScrollOffset = std::clamp(this->_shapeBarScrollOffset, 0.0, maxOffset);
}

void RayTracer::Engine::scrollSceneShapesBar(double delta)
{
    const double visibleHeight = this->_graphic->getHeight() - SHAPE_BAR_HEIGHT;
    const double maxOffset = std::max(0.0, sceneShapesBarContentHeight(this->_sceneShapeLabels.size()) - visibleHeight);

    this->_sceneShapesBarScrollOffset -= delta * SCENE_SHAPES_BAR_SCROLL_STEP;
    this->_sceneShapesBarScrollOffset = std::clamp(this->_sceneShapesBarScrollOffset, 0.0, maxOffset);
}

bool RayTracer::Engine::isMouseOverShapePreview(Rect rect) const
{
    return this->_mouseX >= rect.x && this->_mouseX <= rect.x + rect.w
        && this->_mouseY >= rect.y && this->_mouseY <= rect.y + rect.h;
}

bool RayTracer::Engine::isMouseOverSceneShapesBar() const
{
    return this->_mouseX >= this->_graphic->getWidth() - SCENE_SHAPES_BAR_WIDTH
        && this->_mouseX <= static_cast<int>(this->_graphic->getWidth())
        && this->_mouseY >= SHAPE_BAR_HEIGHT
        && this->_mouseY <= static_cast<int>(this->_graphic->getHeight());
}

void RayTracer::Engine::handleEvent(RayTracer::Event &event)
{
    if (event.type == Event::Type::TextEntered) {
        if (event.keyChar == 27) { // 27 = Escape but too lazy to add a constexpr
            this->_selectedShapePreviewIndex = -1;
            this->_creationPanel.reset();
        } else {
            this->_creationPanel->handleText(event.keyChar);
        }
    }
    if (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::P) {
        std::string time = RayTracer::Utils::getTime();
        this->_graphic->savePPM(time);
        std::cout << "Scene saved as: " << time << " in the screenshots folder." << std::endl;
    }
    if (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::Delete)
        this->deleteSelectedSceneShape();
    if (event.type == RayTracer::Event::Type::KeyPressed) {
        this->_camera->inputpressed(event.key);
        if (this->_camera->iskeypressed())
            this->_cameraMoving = true;
    }
    if (event.type == RayTracer::Event::Type::KeyReleased)
        this->_camera->inputreleased(event.key);

    if (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::Escape) {
        this->_selectedShapePreviewIndex = -1;
        this->_creationPanel.reset();
    }
    if (event.type == RayTracer::Event::Type::MouseMoved) {
        this->_mouseX = event.mouseX;
        this->_mouseY = event.mouseY;
    }
    if (event.type == RayTracer::Event::Type::MouseButtonPressed && event.mouseButton == RayTracer::Event::MouseButton::Left) {
        const double screenWidth = this->_graphic->getWidth();

        this->_mouseX = event.mouseX;
        this->_mouseY = event.mouseY;
        for (std::size_t i = 0; i < this->_shapePreviews.size(); i++) {
            const Rect rect = shapePreviewRectFromIndex(i, this->_shapeBarScrollOffset);

            if (rect.x < 0.0 || rect.x + rect.w > screenWidth)
                continue;
            if (!this->isMouseOverShapePreview(rect))
                continue;
            this->_selectedShapePreviewIndex = i;
            this->_creationPanel = std::make_unique<CreationPanel>(this->_shapePreviews[i], this->_graphic->getWidth() - SCENE_SHAPES_BAR_WIDTH);
            break;
        }
        if (this->isMouseOverSceneShapesBar()) {
            this->_selectedSceneShapeIndex = -1;
            for (std::size_t i = 0; i < this->_sceneShapeLabels.size(); i++) {
                const Rect rect = sceneShapeLabelRectFromIndex(this->_graphic->getWidth(), i, this->_sceneShapesBarScrollOffset);

                if (rect.y + rect.h < SHAPE_BAR_HEIGHT || rect.y > this->_graphic->getHeight())
                    continue;
                if (!this->isMouseOverShapePreview(rect))
                    continue;
                this->_selectedSceneShapeIndex = i;
                break;
            }
        }
        if (this->_creationPanel && this->_creationPanel->handleClick(this->_mouseX, this->_mouseY, *this))
            return;
    }
    if (event.type == RayTracer::Event::Type::MouseWheelScrolled) {
        this->_mouseX = event.mouseX;
        this->_mouseY = event.mouseY;
        if (event.mouseY >= 0 && event.mouseY < SHAPE_BAR_HEIGHT)
            this->scrollShapeBar(event.wheelDelta);
        else if (this->isMouseOverSceneShapesBar())
            this->scrollSceneShapesBar(event.wheelDelta);
    }
}

void RayTracer::Engine::drawShapeBar()
{
    const double screenWidth = this->_graphic->getWidth();

    this->_graphic->drawRectangle({0, 0, screenWidth, SHAPE_BAR_HEIGHT}, {200, 200, 200, 255});
    for (std::size_t i = 0; i < this->_shapePreviews.size(); i++) {
        const Rect rect = shapePreviewRectFromIndex(i, this->_shapeBarScrollOffset);

        if (rect.x < 0.0 || rect.x + rect.w > screenWidth)
            continue;
        this->_shapePreviews[i].draw(*this->_graphic, rect, this->isMouseOverShapePreview(rect) || this->_selectedShapePreviewIndex == i);
    }
}

void RayTracer::Engine::drawSceneShapesBar()
{
    const double barTop = SHAPE_BAR_HEIGHT;
    const double barHeight = this->_graphic->getHeight() - SHAPE_BAR_HEIGHT;
    const unsigned int screenWidth = this->_graphic->getWidth();

    this->_graphic->drawRectangle(
        {screenWidth - SCENE_SHAPES_BAR_WIDTH, barTop, SCENE_SHAPES_BAR_WIDTH, barHeight},
        {200, 200, 200, 255}
    );
    for (std::size_t i = 0; i < this->_sceneShapeLabels.size(); i++) {
        const Rect rect = sceneShapeLabelRectFromIndex(screenWidth, i, this->_sceneShapesBarScrollOffset);

        if (rect.y + rect.h < barTop || rect.y > barTop + barHeight)
            continue;
        if (this->_selectedSceneShapeIndex == i)
            this->_graphic->drawRectangle({rect.x - 4, rect.y - 2, rect.w - 2, rect.h - 2}, {170, 170, 170, 255});
        this->_graphic->drawText(this->_sceneShapeLabels[i], rect.x, rect.y, 14, {0, 0, 0, 255});
    }
}

void RayTracer::Engine::display()
{
    sf::Clock clock;
    const float frameTime = 1. / 60.;

    while (this->_graphic->isOpen()) {
        RayTracer::Event event;

        while (this->_graphic->pollEvent(event, this->_creationPanel ? true : false)) {
            if (event.type == RayTracer::Event::Type::Closed) {
                this->_graphic->close();
                break;
            }
            if (event.type == RayTracer::Event::Type::KeyPressed && event.key == RayTracer::Event::Key::Escape && !this->_creationPanel) {
                this->_graphic->close();
                break;
            }
            this->handleEvent(event);
        }
        if (clock.getElapsedTime().asSeconds() >= frameTime) {
            RayTracer::setCameraMoving(this->_cameraMoving);
            this->_camera->move();
            this->start();
            this->_graphic->clear();
            this->drawShapeBar();
            this->_graphic->drawRayTracer();
            this->drawSceneShapesBar();
            if (this->_creationPanel)
                this->_creationPanel->draw(*this->_graphic);
            this->_graphic->display();
            if (!this->_camera->iskeypressed())
                this->_cameraMoving = false;
            clock.restart();
        }
    }
}
