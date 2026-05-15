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

namespace RayTracer {

class CreationPanel {
    ShapePreview& _shapePreview;

    public:
        explicit CreationPanel(ShapePreview& shapePreview) : _shapePreview(shapePreview) {}
        void draw(IGraphic& graphic) const;
};

}

#endif /* CREATIONPANEL_HPP_ */
