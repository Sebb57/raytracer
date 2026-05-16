/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Engine.hpp
*/

#pragma once
#ifndef ENGINE_HPP_
    #define ENGINE_HPP_

#include "Graphics/CreationPanel.hpp"
#include "Graphics/IGraphic.hpp"
#include "Graphics/ShapePreview.hpp"
#include "DynamicLibrary.hpp"
#include "RayTracer/BVH.hpp"
#include "RayTracer/Camera.hpp"
#include "RayTracer/IShape.hpp"
#include "RayTracer/Lights.hpp"
#include "RayTracer/ShapeParameters.hpp"
#include <memory>
#include <shared_mutex>
#include <string>
#include <vector>

namespace RayTracer {

class Engine {
    typedef IShape *(*ShapeFactory)(const ShapeParameters&);

    std::unique_ptr<IGraphic> _graphic;
    std::unique_ptr<Camera> _camera;
    std::vector<std::unique_ptr<DynamicLibrary>> _shapeLibraries;
    std::vector<std::unique_ptr<IShape>> _shapes;
    std::vector<std::string> _sceneShapeLabels;
    std::vector<IShape*> _infiniteShapes;
    std::vector<IShape*> _boundedShapes;
    std::vector<std::unique_ptr<ILight>> _lights;
    std::vector<ShapePreview> _shapePreviews;
    std::vector<std::string> _shapePreviewPluginPaths;
    BVH _bvh;
    std::vector<std::size_t> _shapeTransformCounts;
    mutable std::shared_mutex _sceneMutex;
    bool _cameraMoving = false;
    double _shapeBarScrollOffset = 0;
    double _sceneShapesBarScrollOffset = 0;
    int _mouseX = 0;
    int _mouseY = 0;
    std::size_t _selectedShapePreviewIndex = -1;
    std::size_t _selectedSceneShapeIndex = -1;
    std::unique_ptr<CreationPanel> _creationPanel;

    DynamicLibrary& loadShapeLibrary(const std::string& path);
    std::unique_ptr<IShape> instantiateShape(const std::string& path, const ShapeParameters& parameters);
    std::string buildSceneShapeLabel(const std::string& path) const;
    void deleteSelectedSceneShape();
    void rebuildBVH();
    void syncBVHTransforms();
    void loadShapePreviews();
    void scrollShapeBar(double delta);
    void scrollSceneShapesBar(double delta);
    bool isMouseOverShapePreview(Rect rect) const;
    bool isMouseOverSceneShapesBar() const;
    void drawShapeBar();
    void drawSceneShapesBar();

    public:
        Engine(const std::string& configPath);
        ~Engine() = default;

        void start();
        void display();
        void handleEvent(RayTracer::Event &event);
        void addShape(const std::string& path, const ShapeParameters& parameters);
};

}

#endif /* ENGINE_HPP_ */
