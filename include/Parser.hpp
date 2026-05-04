/*
** EPITECH PROJECT, 2026
** RayTracer
** File description:
** Parser.hpp
*/

#ifndef PARSER_HPP_
#define PARSER_HPP_

#include <memory>
#include <string>
#include <vector>
#include <libconfig.h++>

#include "RayTracer.hpp"
#include "RayTracer/ShapeParameters.hpp"

namespace RayTracer {
    struct ShapeDef {
        std::string path;
        ShapeParameters params;
    };

    struct Scene {
        std::unique_ptr<Camera> camera;
        std::vector<ShapeDef> shapeDefs;
        std::vector<std::unique_ptr<ILight>> lights;
    };

    class Parser {
        public:
            Parser() = default;
            ~Parser() = default;

            Scene parseFile(const std::string& filename);

        private:
            libconfig::Config _config;

            std::unique_ptr<Camera> parseCamera(const libconfig::Setting& cameraSettings);
            ShapeDef parseSphere(const libconfig::Setting& sphereSettings);
            ShapeDef parsePlane(const libconfig::Setting& planeSettings);
            ShapeDef parseCylinder(const libconfig::Setting& cylinderSettings);
            ShapeDef parseCone(const libconfig::Setting& coneSettings);
            ShapeDef parseTorus(const libconfig::Setting& torusSettings);
            std::unique_ptr<DirectLight> parseDirectLight(const libconfig::Setting& lightSettings);
            std::unique_ptr<AmbientLight> parseAmbientLight(const libconfig::Setting& lightSettings);
    };
}

#endif /* PARSER_HPP_ */