/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** SFML.hpp
*/

#pragma once
#ifndef SFML_HPP_
    #define SFML_HPP_

#include "Graphics/AGraphic.hpp"
#include "RayTracer/Color.hpp"
#include <unordered_map>
#include <memory>
#include <string>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

    #define SFML_CHAR_SIZE 20

namespace RayTracer {

class SFML : public AGraphic {
    std::unique_ptr<sf::RenderWindow> _window;
    std::unique_ptr<sf::Font> _font;
    std::unique_ptr<sf::Text> _text;
    std::unique_ptr<sf::Image> _renderImage;
    std::unordered_map<std::string, std::unique_ptr<sf::Texture>> _loadedTextures;

    void refreshRenderImage();

    public:
        SFML(std::string title);
        ~SFML() = default;

        virtual void drawPixel(double x, double y, Color color) final;
        virtual void drawRectangle(Rect rect, Color color, Color outColor, float outThickness) final;
        virtual void drawSprite(std::string spritePath, Rect rect) final;
        virtual void drawText(std::string textString, double x, double y, unsigned int characterSize, Color color) final;
        virtual double getTextWidth(std::string textString, unsigned int characterSize) const final;
        virtual void clear() final;
        virtual void drawRayTracer() final;
        virtual void display() final;
        virtual bool isOpen() const final;
        virtual void close() final;
        virtual bool pollEvent(Event& event, bool text) final;
        virtual void savePPM(std::filesystem::path fileStem) final;

        virtual unsigned int getWidth() const final;
        virtual unsigned int getHeight() const final;
        virtual unsigned int getRenderWidth() const final;
        virtual unsigned int getRenderHeight() const final;
        virtual void setRenderRightPadding(unsigned int padding) final;
};

}

#endif /* SFML_HPP_ */
