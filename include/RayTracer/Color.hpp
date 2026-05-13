/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Color.hpp
*/

#pragma once
#ifndef COLOR_HPP_
    #define COLOR_HPP_

#include "Math/Vector3D.hpp"
#include <string>

namespace RayTracer {

enum MaterialType {
    PLAIN = 1,
    MIRROR = 2,
    GLASS = 3,
    CUSTOM = 4
};

struct Material {
    MaterialType type = PLAIN;
    double ior = 1.0;
    std::string asset;

    Material() = default;
    Material(MaterialType type) : type(type) {}
    ~Material() = default;

    static Material Glass(double ior = 1.5) {
        Material m;
        m.type = GLASS;
        m.ior = ior;
        return m;
    }
    static Material Mirror() {
        Material m;
        m.type = MIRROR;
        return m;
    }
    static Material Custom(const std::string& asset) {
        Material m;
        m.type = CUSTOM;
        m.asset = asset;
        return m;
    }
};

struct Color {
    double r = 0;
    double g = 0;
    double b = 0;
    double a = 255;

    Material material;

    Color() = default;
    Color(double r, double g, double b, double a, Material material);
    Color(double r, double g, double b, double a);
    ~Color() = default;

    Color operator+=(const Color& other);
    Color operator*(double value) const;

    static Color mixColor(const Color& left, const Color& right);
};

}

#endif /* COLOR_HPP_ */
