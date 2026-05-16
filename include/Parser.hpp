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
#include "RayTracer/Color.hpp"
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
        std::unordered_map<std::string, RayTracer::MaterialType> _materialMap = {
            {std::string("PLAIN"), RayTracer::MaterialType::PLAIN},
            {std::string("MIRROR"), RayTracer::MaterialType::MIRROR},
            {std::string("GLASS"), RayTracer::MaterialType::GLASS},
            {std::string("CUSTOM"), RayTracer::MaterialType::CUSTOM}
        };

        public:
            // CTOR && DTOR
            Parser() = default;
            ~Parser() = default;

            // Main function
            Scene parseFile(const std::string& filename);

        private:
            libconfig::Config _config;

            // Camera parser
            std::unique_ptr<Camera> parseCamera(const libconfig::Setting& cameraSettings);

            // Shapes parser
            ShapeDef parseSphere(const libconfig::Setting& sphereSettings);
            ShapeDef parsePlane(const libconfig::Setting& planeSettings);
            ShapeDef parseInfiniteCylinder(const libconfig::Setting& cylinderSettings);
            ShapeDef parseCylinder(const libconfig::Setting& cylinderSettings);
            ShapeDef parseInfiniteCone(const libconfig::Setting& coneSettings);
            ShapeDef parseCone(const libconfig::Setting& coneSettings);
            ShapeDef parseTorus(const libconfig::Setting& torusSettings);
            ShapeDef parseTangleCube(const libconfig::Setting& TangleCubeSetting);

            // Lights parser
            std::unique_ptr<DirectLight> parseDirectLight(const libconfig::Setting& lightSettings);
            std::unique_ptr<PointLight> parsePointLight(const libconfig::Setting& lightSettings);
            std::unique_ptr<AmbientLight> parseAmbientLight(const libconfig::Setting& lightSettings);

            // Secondary functions
            Math::Point3D setPosition(const libconfig::Setting& settings);
            Math::Vector3D setVector(const libconfig::Setting& settings, double defaultX, double defaultY, double defaultZ);
            Color setColor(const libconfig::Setting& settings);
            void fillShapeParameters(const libconfig::Setting& settings, ShapeDef& def, const std::string& path);
    };
}

#endif /* PARSER_HPP_ */
