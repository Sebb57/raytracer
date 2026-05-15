/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Textures.hpp
*/

#ifndef TEXTURES_HPP_
    #define TEXTURES_HPP_

#include "RayTracer/Color.hpp"
#include <SFML/Graphics/Image.hpp>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

struct TextureData {
    std::size_t width = 0;
    std::size_t height = 0;
    std::vector<std::uint8_t> pixels;

    std::mutex textureCacheMutex;
    std::unordered_map<std::string, std::shared_ptr<TextureData>> textureCache;

    std::string normalizeTexturePath(const std::string& assetPath)
    {
        std::error_code error;

        std::filesystem::path absolutePath = std::filesystem::absolute(assetPath, error);
        if (error)
            return assetPath;
        return absolutePath.lexically_normal().string();
    }

    std::shared_ptr<TextureData> loadTexture(const std::string& assetPath)
    {
        std::shared_ptr<TextureData> texture = std::make_shared<TextureData>();
        sf::Image image;

        if (!image.loadFromFile(assetPath))
            return nullptr;
        sf::Vector2u size = image.getSize();
        texture->width = size.x;
        texture->height = size.y;
        const std::uint8_t* rawPixels = image.getPixelsPtr();
        if (!rawPixels || texture->width == 0 || texture->height == 0)
            return nullptr;
        texture->pixels.assign(rawPixels, rawPixels + (texture->width * texture->height * 4));
        return texture;
    }

    std::shared_ptr<TextureData> getCachedTexture(const std::string& assetPath)
    {
        std::string cacheKey = normalizeTexturePath(assetPath);
        std::lock_guard<std::mutex> lock(textureCacheMutex);
        auto cacheIt = textureCache.find(cacheKey);

        if (cacheIt != textureCache.end())
            return cacheIt->second;
        std::shared_ptr<TextureData> texture = loadTexture(cacheKey);
        if (texture)
            textureCache.emplace(cacheKey, texture);
        return texture;
    }

    RayTracer::Color sampleTexture(const TextureData& texture, double u, double v)
    {
        double wrappedU = u - std::floor(u);
        double clampedV = std::clamp(v, 0.0, 1.0);

        std::size_t pixelX = std::min(static_cast<std::size_t>(wrappedU * texture.width), texture.width - 1);
        std::size_t pixelY = std::min(static_cast<std::size_t>(clampedV * texture.height), texture.height - 1);
        std::size_t pixelIndex = ((pixelY * texture.width) + pixelX) * 4;
        return RayTracer::Color(
            texture.pixels[pixelIndex],
            texture.pixels[pixelIndex + 1],
            texture.pixels[pixelIndex + 2],
            texture.pixels[pixelIndex + 3]
        );
    }
};

#endif /* TEXTURES_HPP_ */
