/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** Utils.hpp
*/

#pragma once
#include <string>
#ifndef UTILS_HPP_
    #define UTILS_HPP_

namespace RayTracer {

class Utils {
    public:
        static double toRadians(double angle);
        static std::string getTime();
};

}

#endif /* UTILS_HPP_ */
