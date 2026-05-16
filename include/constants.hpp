/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** constants.hpp
*/

#pragma once
#ifndef CONSTANTS_HPP_
    #define CONSTANTS_HPP_

    #define SUCCESS 0
    #define FAILURE 84
    #define RAYDEPTH 4
    #define RENDER_TILE_SIZE 16
    #define INV_RENDER_TILE_SIZE 1 / RENDER_TILE_SIZE
    #define LIGHTSAMPLES 50

    #define SHAPE_BAR_HEIGHT 100.

enum DynamicLibraryType {
    TYPE_SHAPE = 0
};

#endif /* CONSTANTS_HPP_ */
