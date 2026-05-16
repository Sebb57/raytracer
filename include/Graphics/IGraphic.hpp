/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** IGraphic.hpp
*/

#pragma once
#ifndef IGRAPHIC_HPP_
    #define IGRAPHIC_HPP_

#include "RayTracer/Color.hpp"
#include <exception>
#include <filesystem>
#include <string>

    #define FONT_PATH "assets/Arial Regular.ttf"
    #define PPM_DIR std::filesystem::path("screenshots/")

namespace RayTracer {

struct Event {
    enum class Type {
        None,
        Closed,
        KeyPressed,
        KeyReleased,
        TextEntered,
        MouseWheelScrolled,
        MouseMoved,
        MouseButtonPressed
    };

    enum class Key {
        Unknown,
        Escape,
        Space,
        Shift,
        S,
        A,
        E,
        Left,
        Right,
        Up,
        Down,
        Delete,
        Z,
        Q,
        D,
        P
    };

    enum class MouseButton {
        None,
        Left,
        Right,
        Middle
    };

    Type type = Type::None;
    Key key = Key::Unknown;
    char keyChar = '\0';
    MouseButton mouseButton = MouseButton::None;
    double wheelDelta = 0.0;
    int mouseX = 0;
    int mouseY = 0;
};

struct Rect {
    double x;
    double y;
    double w;
    double h;
};

class IGraphic {
    public:
        virtual ~IGraphic() = default;
        virtual void drawPixel(double x, double y, Color color) = 0;
        virtual void drawRectangle(Rect rect, Color color, Color outColor = {0, 0, 0, 0}, float outThickness = 0) = 0;
        virtual void drawSprite(std::string spritePath, Rect rect) = 0;
        virtual void drawText(std::string textString, double x, double y, unsigned int characterSize = 20, Color color = {0, 0, 0, 255}) = 0;
        virtual double getTextWidth(std::string textString, unsigned int characterSize = 20) const = 0;
        virtual void clear() = 0;
        virtual void drawRayTracer() = 0;
        virtual void display() = 0;
        virtual bool isOpen() const = 0;
        virtual void close() = 0;
        virtual bool pollEvent(Event& event, bool text = false) = 0;
        virtual void savePPM(std::filesystem::path fileStem) = 0;

        virtual unsigned int getWidth() const = 0;
        virtual unsigned int getHeight() const = 0;
        virtual unsigned int getRenderWidth() const = 0;
        virtual unsigned int getRenderHeight() const = 0;
        virtual void setRenderRightPadding(unsigned int padding) = 0;
};

class GraphicException : public std::exception {
    std::string _msg;

    public:
        GraphicException(std::string msg) : _msg(msg) {}
        ~GraphicException() = default;
        const char* what() const noexcept { return this->_msg.c_str(); }
};

class FontLoadFailed : public GraphicException{
    public:
        FontLoadFailed() : GraphicException("Couldn't load the font") {}
        ~FontLoadFailed() = default;
};

class FileSaveFailed : public GraphicException{
    public:
        FileSaveFailed() : GraphicException("Couldn't save the render") {}
        ~FileSaveFailed() = default;
};

}

#endif /* IGRAPHIC_HPP_ */
