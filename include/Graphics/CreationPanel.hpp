/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** CreationPanel.hpp
*/

#pragma once
#ifndef CREATIONPANEL_HPP_
    #define CREATIONPANEL_HPP_

#include "Graphics/IGraphic.hpp"
#include "Graphics/ShapePreview.hpp"
#include <array>
#include <string_view>

namespace RayTracer {

class CreationPanel {
    ShapePreview& _shapePreview;
    std::size_t _selectedTextBox = -1;
    double _panelX;

    static constexpr std::array<std::string_view, 4> _fields = {
        "Position:",
        "Rotation:",
        "Scale:",
        "Color:"
    };

    public:
        explicit CreationPanel(ShapePreview& shapePreview) : _shapePreview(shapePreview) {}
        bool handleClick(double mouseX, double mouseY);
        void draw(IGraphic& graphic);
};

}

#endif /* CREATIONPANEL_HPP_ */
