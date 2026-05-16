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

class Engine;

class CreationPanel {
    ShapePreview& _shapePreview;
    double _anchorX;
    std::size_t _selectedTextBox = -1;
    double _panelX;
    std::array<std::string, 4> _fieldsInput;

    static constexpr std::array<std::string_view, 4> _fields = {
        "Position:",
        "Rotation:",
        "Scale:",
        "Color:"
    };

    public:
        CreationPanel(ShapePreview& shapePreview, double anchorX);
        bool handleClick(double mouseX, double mouseY, Engine& engine);
        bool handleText(char c);
        void draw(IGraphic& graphic);
};

}

#endif /* CREATIONPANEL_HPP_ */
