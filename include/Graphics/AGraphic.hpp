/*
** EPITECH PROJECT, 2026
** Raytracer
** File description:
** AGraphic.hpp
*/

#pragma once
#ifndef AGRAPHIC_HPP_
    #define AGRAPHIC_HPP_

#include "Graphics/IGraphic.hpp"

namespace RayTracer {

class AGraphic : public IGraphic {
    protected:
        std::uint16_t _shapeBarSize = 100;
        std::uint16_t _renderRightPadding = 0;

    public:
        AGraphic() = default;
        ~AGraphic() = default;
};

}

#endif /* AGRAPHIC_HPP_ */
