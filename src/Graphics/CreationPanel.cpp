/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** CreationPanel.cpp
*/

#include "constants.hpp"
#include "Graphics/CreationPanel.hpp"
#include <string>

namespace {

constexpr double PANEL_WIDTH = 290;
constexpr double PANEL_HEIGHT = 460;
constexpr double PANEL_Y = SHAPE_BAR_HEIGHT + 20;

double getFieldY(const size_t i)
{
    return PANEL_Y + 210 + (i * 44);
}

}

RayTracer::CreationPanel::CreationPanel(ShapePreview& shapePreview) : _shapePreview(shapePreview)
{
    this->_fieldsInput.fill("0, 0, 0");
}

bool RayTracer::CreationPanel::handleClick(double mouseX, double mouseY)
{
    for (std::size_t i = 0; i < this->_fields.size(); i++) {
        const Rect rect = {this->_panelX + 25, getFieldY(i) + 22, PANEL_WIDTH - 50, 18};

        if (mouseX >= rect.x && mouseX <= rect.x + rect.w &&
            mouseY >= rect.y && mouseY <= rect.y + rect.h) {
                this->_selectedTextBox = i;
                return true;
            }
    }
    this->_selectedTextBox = -1;
    return false;
}

bool RayTracer::CreationPanel::handleText(char c)
{
    (void) c;
    if (this->_selectedTextBox >= this->_fieldsInput.size())
        return false;

    if ((c >= '0' && c <= '9') || c == ',' || c == ' ')
        this->_fieldsInput[this->_selectedTextBox] += c;
    if (c == '\b')
        this->_fieldsInput[this->_selectedTextBox].pop_back();
    return true;
}

void RayTracer::CreationPanel::draw(IGraphic& graphic)
{
    this->_panelX = graphic.getWidth() - PANEL_WIDTH - 20;
    const Rect previewRect = {this->_panelX + 25, PANEL_Y + 55, 120, 120};
    
    graphic.drawRectangle({this->_panelX, PANEL_Y, PANEL_WIDTH, PANEL_HEIGHT}, {238, 242, 247, 255});
    graphic.drawText("Create Shape", this->_panelX + 25, PANEL_Y + 18, 18, {15, 28, 45, 255});
    graphic.drawText(this->_shapePreview.getLabel(), this->_panelX + 160, PANEL_Y + 85, 16, {35, 55, 95, 255});
    graphic.drawText("Preview", this->_panelX + 160, PANEL_Y + 112, 12, {90, 105, 130, 255});
    this->_shapePreview.draw(graphic, previewRect, false);
    graphic.drawRectangle({this->_panelX + 25, PANEL_Y + 190, PANEL_WIDTH - 50, 1}, {205, 213, 224, 255});
    for (std::size_t i = 0; i < this->_fields.size(); i++) {
        const double fieldY = getFieldY(i);

        graphic.drawText(std::string(this->_fields[i]), this->_panelX + 25, fieldY, 14, {35, 45, 60, 255});
        if (i == this->_selectedTextBox)
            graphic.drawRectangle({this->_panelX + 25, fieldY + 22, PANEL_WIDTH - 50, 18}, {250, 251, 253, 255}, {200, 210, 220, 255}, 2);
        else
            graphic.drawRectangle({this->_panelX + 25, fieldY + 22, PANEL_WIDTH - 50, 18}, {250, 251, 253, 255});
        graphic.drawText(this->_fieldsInput[i], this->_panelX + 27, fieldY + 24, 14, {35, 45, 60, 255});
    }
    graphic.drawRectangle({this->_panelX + 25, PANEL_Y + PANEL_HEIGHT - 60, PANEL_WIDTH - 50, 34}, {210, 220, 235, 255});
    graphic.drawText("Create", this->_panelX + 48, PANEL_Y + PANEL_HEIGHT - 53, 14, {50, 70, 105, 255});
}
