/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Textures.hpp
*/

#ifndef TEXTURES_HPP_
    #define TEXTURES_HPP_

#include "RayTracer/Ray.hpp"
#include "RayTracer/Color.hpp"
#include "RayTracer/IShape.hpp"
#include "RayTracer/Lights.hpp"
#include "Utils.hpp"
#include <Magick++.h>
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <mutex>
#include <numbers>
#include <string>
#include <unordered_map>
#include <vector>

struct TextureData {
    std::size_t width = 0;
    std::size_t height = 0;
    std::vector<std::uint8_t> pixels;

    std::mutex textureCacheMutex;
    std::unordered_map<std::string, std::shared_ptr<TextureData>> textureCache;
    std::once_flag magickInitFlag;

    void initializeTextureBackend()
    {
        std::call_once(magickInitFlag, []() {
            Magick::InitializeMagick(nullptr);
        });
    }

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
        initializeTextureBackend();

        auto texture = std::make_shared<TextureData>();

        try {
            Magick::Image image(assetPath);

            image.alphaChannel(Magick::ActivateAlphaChannel);
            texture->width = image.columns();
            texture->height = image.rows();
            texture->pixels.resize(texture->width * texture->height * 4);
            image.write(0, 0, texture->width, texture->height, "RGBA", Magick::CharPixel, texture->pixels.data());
        } catch (const Magick::Exception&) {
            return nullptr;
        }

        if (texture->width == 0 || texture->height == 0 || texture->pixels.empty())
            return nullptr;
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

        return RayTracer::Color(texture.pixels[pixelIndex],
                                texture.pixels[pixelIndex + 1],
                                texture.pixels[pixelIndex + 2],
                                texture.pixels[pixelIndex + 3]
        );
    }
};

#endif /* TEXTURES_HPP_ */

