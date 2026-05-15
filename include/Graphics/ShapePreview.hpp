/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** ShapePreview
*/

#pragma once
#ifndef SHAPEPREVIEW_HPP_
    #define SHAPEPREVIEW_HPP_

#include "Graphics/IGraphic.hpp"
#include <string>

namespace RayTracer {

class ShapePreview {
    std::string _shapeName;
    std::string _spritePath;
    std::string _label;

    static std::string buildSpritePath(const std::string& shapeName);
    static std::string buildLabel(const std::string& shapeName);

    public:
        explicit ShapePreview(const std::string& shapeName);
        ~ShapePreview() = default;

        const std::string& getShapeName() const noexcept { return this->_shapeName; }
        const std::string& getLabel() const noexcept { return this->_label; }
        void draw(IGraphic& graphic, Rect rect, bool hovered) const;
};

}

#endif /* SHAPEPREVIEW_HPP_ */
