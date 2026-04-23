/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** main.cpp
*/

#include "constants.hpp"
#include "RayTracer/Engine.hpp"
#include <exception>
#include <iostream>

int main(void)
{
    RayTracer::Engine engine;

    try {
        engine.start();
        engine.display();
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return FAILURE;
    }

    return SUCCESS;
}
