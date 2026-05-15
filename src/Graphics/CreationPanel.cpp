/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** CreationPanel.cpp
*/

#include "constants.hpp"
#include "Graphics/CreationPanel.hpp"
#include <string>
#include <vector>

namespace {

constexpr double PANEL_WIDTH = 290;
constexpr double PANEL_HEIGHT = 460;

}

void RayTracer::CreationPanel::draw(IGraphic& graphic) const
{
    const double panelX = graphic.getWidth() - PANEL_WIDTH - 20;
    const double panelY = SHAPE_BAR_HEIGHT + 20;
    const Rect previewRect = {panelX + 25, panelY + 55, 120, 120};
    const std::vector<std::string> fields = {
        "Position:  x  y  z",
        "Rotation:  x  y  z",
        "Scale:     x  y  z",
        "Color:     r  g  b"
    };

    graphic.drawRectangle({panelX, panelY, PANEL_WIDTH, PANEL_HEIGHT}, {238, 242, 247, 255});
    graphic.drawText("Create Shape", panelX + 25, panelY + 18, 18, {15, 28, 45, 255});
    graphic.drawText(this->_shapePreview.getLabel(), panelX + 160, panelY + 85, 16, {35, 55, 95, 255});
    graphic.drawText("Preview", panelX + 160, panelY + 112, 12, {90, 105, 130, 255});
    this->_shapePreview.draw(graphic, previewRect, false);
    graphic.drawRectangle({panelX + 25, panelY + 190, PANEL_WIDTH - 50, 1}, {205, 213, 224, 255});
    for (std::size_t i = 0; i < fields.size(); i++) {
        const double fieldY = panelY + 210 + (i * 44);

        graphic.drawText(fields[i], panelX + 25, fieldY, 14, {35, 45, 60, 255});
        graphic.drawRectangle({panelX + 25, fieldY + 22, PANEL_WIDTH - 50, 18}, {250, 251, 253, 255});
    }
    graphic.drawRectangle({panelX + 25, panelY + PANEL_HEIGHT - 60, PANEL_WIDTH - 50, 34}, {210, 220, 235, 255});
    graphic.drawText("Create", panelX + 48, panelY + PANEL_HEIGHT - 53, 14, {50, 70, 105, 255});
}
