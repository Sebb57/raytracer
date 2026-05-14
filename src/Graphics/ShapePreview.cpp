/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** ShapePreview
*/

#include "Graphics/ShapePreview.hpp"
#include <algorithm>
#include <cctype>

namespace {

constexpr double PREVIEW_INSET = 5.0;
constexpr double PREVIEW_LABEL_GAP = 2.0;
constexpr double PREVIEW_BOTTOM_PADDING = 2.0;
constexpr unsigned int PREVIEW_LABEL_SIZE = 10;
const RayTracer::Color PREVIEW_CARD_COLOR = {255, 255, 255, 255};
const RayTracer::Color PREVIEW_HOVER_COLOR = {225, 235, 255, 255};
const RayTracer::Color PREVIEW_TEXT_COLOR = {0, 0, 0, 255};
const RayTracer::Color PREVIEW_TEXT_HOVER_COLOR = {20, 60, 140, 255};

}

std::string RayTracer::ShapePreview::buildSpritePath(const std::string& shapeName)
{
    return "assets/" + shapeName + ".png";
}

std::string RayTracer::ShapePreview::buildLabel(const std::string& shapeName)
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

RayTracer::ShapePreview::ShapePreview(const std::string& shapeName) :
    _shapeName(shapeName),
    _spritePath(buildSpritePath(shapeName)),
    _label(buildLabel(shapeName))
{}

void RayTracer::ShapePreview::draw(IGraphic& graphic, Rect rect, bool hovered) const
{
    const double labelAreaHeight = PREVIEW_LABEL_SIZE + PREVIEW_LABEL_GAP + PREVIEW_BOTTOM_PADDING;
    const double previewSize = (rect.h - labelAreaHeight) < rect.w ? (rect.h - labelAreaHeight) : rect.w;
    const Rect previewRect = {rect.x + ((rect.w - previewSize) / 2.0), rect.y, previewSize, previewSize};

    if (hovered)
        graphic.drawRectangle(rect, PREVIEW_HOVER_COLOR);
    graphic.drawRectangle(previewRect, PREVIEW_CARD_COLOR);
    graphic.drawSprite(this->_spritePath, {previewRect.x + PREVIEW_INSET, previewRect.y + PREVIEW_INSET, previewRect.w - (PREVIEW_INSET * 2), previewRect.h - (PREVIEW_INSET * 2)});
    graphic.drawText(
        this->_label,
        rect.x + ((rect.w - graphic.getTextWidth(this->_label, PREVIEW_LABEL_SIZE)) / 2),
        previewRect.y + previewRect.h + PREVIEW_LABEL_GAP,
        PREVIEW_LABEL_SIZE,
        hovered ? PREVIEW_TEXT_HOVER_COLOR : PREVIEW_TEXT_COLOR
    );
}
