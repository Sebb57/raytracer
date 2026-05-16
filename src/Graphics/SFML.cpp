/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** SFML.cpp
*/

#include "Graphics/SFML.hpp"
#include <fstream>
#include <memory>

namespace {

RayTracer::Event::Key convertKey(sf::Keyboard::Key key)
{
    switch (key) {
        case sf::Keyboard::Escape:
            return RayTracer::Event::Key::Escape;
        case sf::Keyboard::S:
            return RayTracer::Event::Key::S;
        case sf::Keyboard::Left:
            return RayTracer::Event::Key::Left;
        case sf::Keyboard::Right:
            return RayTracer::Event::Key::Right;
        case sf::Keyboard::Up:
            return RayTracer::Event::Key::Up;
        case sf::Keyboard::Down:
            return RayTracer::Event::Key::Down;
        case sf::Keyboard::Delete:
            return RayTracer::Event::Key::Delete;
        case sf::Keyboard::Z:
            return RayTracer::Event::Key::Z;
        case sf::Keyboard::P:
            return RayTracer::Event::Key::P;
        case sf::Keyboard::Q:
            return RayTracer::Event::Key::Q;
        case sf::Keyboard::D:
            return RayTracer::Event::Key::D;
        case sf::Keyboard::A:
            return RayTracer::Event::Key::A;
        case sf::Keyboard::E:
            return RayTracer::Event::Key::E;
        case sf::Keyboard::Space:
            return RayTracer::Event::Key::Space;
        case sf::Keyboard::LShift:
            return RayTracer::Event::Key::Shift;
        default:
            return RayTracer::Event::Key::Unknown;
    }
}

RayTracer::Event::MouseButton convertMouseButton(sf::Mouse::Button button)
{
    switch (button) {
        case sf::Mouse::Left:
            return RayTracer::Event::MouseButton::Left;
        case sf::Mouse::Right:
            return RayTracer::Event::MouseButton::Right;
        case sf::Mouse::Middle:
            return RayTracer::Event::MouseButton::Middle;
        default:
            return RayTracer::Event::MouseButton::None;
    }
}

sf::Color convertColor(RayTracer::Color color)
{
    return sf::Color(std::clamp(color.r, 0., 255.), std::clamp(color.g, 0., 255.), std::clamp(color.b, 0., 255.), color.a);
}

}

void RayTracer::SFML::refreshRenderImage()
{
    sf::Vector2u windowSize = this->_window->getSize();

    this->_renderImage->create(
        windowSize.x > this->_renderRightPadding ? windowSize.x - this->_renderRightPadding : 0,
        windowSize.y > this->_shapeBarSize ? windowSize.y - this->_shapeBarSize : 0,
        sf::Color::Black
    );
}

RayTracer::SFML::SFML(std::string title)
{
    this->_window = std::make_unique<sf::RenderWindow>(sf::VideoMode(800, 800), title);
    this->_window->setFramerateLimit(60);
    this->_font = std::make_unique<sf::Font>();
    this->_text = std::make_unique<sf::Text>();

    this->_renderImage = std::make_unique<sf::Image>();
    this->refreshRenderImage();

    if (!this->_font->loadFromFile(FONT_PATH))
        throw FontLoadFailed();
    this->_text->setFont(*this->_font);
    this->_text->setCharacterSize(SFML_CHAR_SIZE);
    this->_text->setFillColor(sf::Color::Black);
}

void RayTracer::SFML::drawPixel(double x, double y, Color color)
{
    auto size = _renderImage->getSize();

    if (x < 0 || y < 0 || x >= (int)size.x || y >= (int)size.y)
        return;
    this->_renderImage->setPixel(x, y, convertColor(color));
}

void RayTracer::SFML::drawRectangle(Rect rect, Color color, Color outColor, float outThickness)
{
    sf::RectangleShape rectangle(sf::Vector2f(rect.w, rect.h));

    rectangle.setPosition(sf::Vector2f(rect.x, rect.y));
    rectangle.setFillColor(convertColor(color));
    rectangle.setOutlineColor(convertColor(outColor));
    rectangle.setOutlineThickness(outThickness);
    this->_window->draw(rectangle);
}

void RayTracer::SFML::drawSprite(std::string spritePath, Rect rect)
{
    sf::Texture texture;

    if (this->_loadedTextures.count(spritePath))
        texture = *this->_loadedTextures[spritePath];
    else {
        texture.loadFromFile(spritePath);
        this->_loadedTextures[spritePath] = std::make_unique<sf::Texture>(texture);
    }

    sf::Sprite sprite(texture);
    sprite.setPosition(sf::Vector2f(rect.x, rect.y));
    sf::Vector2u textureSize = texture.getSize();
    sprite.setScale(sf::Vector2f(rect.w / textureSize.x, rect.h / textureSize.y));
    this->_window->draw(sprite);
}

void RayTracer::SFML::drawText(std::string textString, double x, double y, unsigned int characterSize, Color color)
{
    sf::Text text;

    text.setFont(*this->_font);
    text.setFillColor(convertColor(color));
    text.setString(textString);
    text.setCharacterSize(characterSize);
    text.setPosition(sf::Vector2f(x, y));
    this->_window->draw(text);
}

double RayTracer::SFML::getTextWidth(std::string textString, unsigned int characterSize) const
{
    sf::Text text;

    text.setFont(*this->_font);
    text.setString(textString);
    text.setCharacterSize(characterSize);
    return text.getLocalBounds().width;
}

void RayTracer::SFML::drawRayTracer()
{
    sf::Texture texture;
    texture.loadFromImage(*this->_renderImage);
    sf::Sprite sprite(texture);
    sprite.setPosition(sf::Vector2f(0, this->_shapeBarSize));
    this->_window->draw(sprite);
}

void RayTracer::SFML::display()
{
    this->_window->display();
}

void RayTracer::SFML::clear()
{
    this->_window->clear();
}

bool RayTracer::SFML::isOpen() const
{
    return this->_window->isOpen();
}

void RayTracer::SFML::savePPM(std::filesystem::path fileStem)
{
    sf::Vector2u size = this->_renderImage->getSize();
    const sf::Uint8* pixels = this->_renderImage->getPixelsPtr();

    std::filesystem::create_directory(PPM_DIR);
    if (!std::filesystem::exists(PPM_DIR))
        if (!std::filesystem::create_directory(PPM_DIR))
            throw FileSaveFailed();
    std::ofstream file(PPM_DIR / (fileStem.string() + ".ppm"), std::ios::binary);
    if (!file)
        throw FileSaveFailed();

    file << "P6\n" << size.x << " " << size.y << "\n255\n";

    for (unsigned int i = 0; i < size.x * size.y; ++i) {
        file.put(pixels[i*4 + 0]);
        file.put(pixels[i*4 + 1]);
        file.put(pixels[i*4 + 2]);
    }
}

void RayTracer::SFML::close()
{
    this->_window->close();
}

bool RayTracer::SFML::pollEvent(Event& event, bool text)
{
    sf::Event sfEvent;

    event = {};
    if (!this->_window->pollEvent(sfEvent))
        return false;
    switch (sfEvent.type) {
        case sf::Event::Closed:
            event.type = Event::Type::Closed;
            break;
        case sf::Event::MouseWheelScrolled:
            event.type = Event::Type::MouseWheelScrolled;
            event.wheelDelta = sfEvent.mouseWheelScroll.delta;
            event.mouseX = sfEvent.mouseWheelScroll.x;
            event.mouseY = sfEvent.mouseWheelScroll.y;
            break;
        case sf::Event::MouseMoved:
            event.type = Event::Type::MouseMoved;
            event.mouseX = sfEvent.mouseMove.x;
            event.mouseY = sfEvent.mouseMove.y;
            break;
        case sf::Event::MouseButtonPressed:
            event.type = Event::Type::MouseButtonPressed;
            event.mouseButton = convertMouseButton(sfEvent.mouseButton.button);
            event.mouseX = sfEvent.mouseButton.x;
            event.mouseY = sfEvent.mouseButton.y;
            break;
        default:
            break;
    }
    if (!text)
        switch (sfEvent.type) {
            case sf::Event::KeyPressed:
                event.type = Event::Type::KeyPressed;
                event.key = convertKey(sfEvent.key.code);
                break;
            case sf::Event::KeyReleased:
                event.type = Event::Type::KeyReleased;
                event.key = convertKey(sfEvent.key.code);
                break;
            default:
                break;
        }
    else
        if (sfEvent.type == sf::Event::TextEntered) {
            event.type = Event::Type::TextEntered;
            event.keyChar = sfEvent.text.unicode;
        }
    return true;
}

unsigned int RayTracer::SFML::getWidth() const
{
    return this->_window->getSize().x;
}

unsigned int RayTracer::SFML::getHeight() const
{
    return this->_window->getSize().y;
}

unsigned int RayTracer::SFML::getRenderWidth() const
{
    return this->_renderImage->getSize().x;
}

unsigned int RayTracer::SFML::getRenderHeight() const
{
    return this->_renderImage->getSize().y;
}

void RayTracer::SFML::setRenderRightPadding(unsigned int padding)
{
    this->_renderRightPadding = padding;
    this->refreshRenderImage();
}
