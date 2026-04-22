/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Color.hpp
*/

#pragma once
#ifndef COLOR_HPP_
    #define COLOR_HPP_

namespace RayTracer {

struct Color {
    double r = 0;
    double g = 0;
    double b = 0;
    double a = 255;

    Color() = default;
    Color(double r, double g, double b, double a);
    ~Color() = default;

    Color operator+=(const Color& other);
    Color operator*(double value) const;

    static Color mixColor(const Color& left, const Color& right);
};

}

#endif /* COLOR_HPP_ */
