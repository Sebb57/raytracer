/*
** EPITECH PROJECT, 2026
** Quentin
** File description:
** Parser
*/

#include "Parser.hpp"
#include "RayTracer/Color.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace RayTracer;

Scene Parser::parseFile(const std::string& filename)
{
    Scene scene;
    this->_config.readFile(filename.c_str());

    if (this->_config.exists("camera")) {
        scene.camera = parseCamera(this->_config.lookup("camera"));
    }

    if (this->_config.exists("primitives")){
        const libconfig::Setting& primitives = this->_config.lookup("primitives");

        if (primitives.exists("spheres")) {
            const libconfig::Setting& spheres = primitives["spheres"];
            for (int i = 0; i < spheres.getLength(); ++i)
                scene.shapeDefs.push_back(parseSphere(spheres[i]));
        }

        if (primitives.exists("planes")) {
            const libconfig::Setting& planes = primitives["planes"];
            for (int i = 0; i < planes.getLength(); ++i)
                scene.shapeDefs.push_back(parsePlane(planes[i]));
        }

        if (primitives.exists("cylinders")) {
            const libconfig::Setting& cylinders = primitives["cylinders"];
            for (int i = 0; i < cylinders.getLength(); ++i)
                scene.shapeDefs.push_back(parseCylinder(cylinders[i]));
        }

        if (primitives.exists("infinite_cylinders")) {
            const libconfig::Setting& infinite_cylinders = primitives["infinite_cylinders"];
            for (int i = 0; i < infinite_cylinders.getLength(); ++i)
                scene.shapeDefs.push_back(parseInfiniteCylinder(infinite_cylinders[i]));
        }

        if (primitives.exists("cones")) {
            const libconfig::Setting& cones = primitives["cones"];
            for (int i = 0; i < cones.getLength(); ++i)
                scene.shapeDefs.push_back(parseCone(cones[i]));
        }

        if (primitives.exists("infinite_cones")) {
            const libconfig::Setting& infiniteCones = primitives["infinite_cones"];
            for (int i = 0; i < infiniteCones.getLength(); ++i)
                scene.shapeDefs.push_back(parseInfiniteCone(infiniteCones[i]));
        }

        if (primitives.exists("torus")) {
            const libconfig::Setting& torus = primitives["torus"];
            for (int i = 0; i < torus.getLength(); ++i)
                scene.shapeDefs.push_back(parseTorus(torus[i]));
        }

        if (primitives.exists("tanglecube")) {
            const libconfig::Setting& tanglecube = primitives["tanglecube"];
            for (int i = 0; i < tanglecube.getLength(); ++i)
                scene.shapeDefs.push_back(parseTangleCube(tanglecube[i]));
        }       
    }

    if (this->_config.exists("lights")){
        const libconfig::Setting& lights = this->_config.lookup("lights");
        if (lights.exists("ambient")) {
            scene.lights.push_back(parseAmbientLight(lights["ambient"]));
        }
        if (lights.exists("direct")) {
            const libconfig::Setting& directs = lights["direct"];
            for (int i = 0; i < directs.getLength(); ++i)
                scene.lights.push_back(parseDirectLight(directs[i]));
        }
        if (lights.exists("point")) {
            const libconfig::Setting& points = lights["point"];
            for (int i = 0; i < points.getLength(); ++i)
                scene.lights.push_back(parsePointLight(points[i]));
        }
    }

    return scene;
}

std::unique_ptr<Camera> Parser::parseCamera(const libconfig::Setting& cameraSettings)
{
    Math::Point3D origin = setPosition(cameraSettings);
    Math::Vector3D rotation(0.0, 0.0, 0.0);
    if (cameraSettings.exists("rotation")) {
        rotation = setVector(cameraSettings["rotation"], 0.0, 0.0, 0.0);
    }

    double fov = 0.0;
    cameraSettings.lookupValue("fieldOfView", fov);

    double aspectRatio = 0.0;
    if (cameraSettings.exists("resolution")) {
        const auto& res = cameraSettings["resolution"];
        double width = 0.0, height = 1.0;
        res.lookupValue("width", width);
        res.lookupValue("height", height);
        if (height != 0.0)
            aspectRatio = width / height;
    }

    return std::make_unique<Camera>(origin, rotation, fov, aspectRatio);
}

ShapeDef Parser::parseSphere(const libconfig::Setting& sphereSettings)
{
    ShapeDef def;
    fillShapeParameters(sphereSettings, def, "plugins/libraytracer_shape_sphere.so");
    return def;
}

ShapeDef Parser::parsePlane(const libconfig::Setting& planeSettings)
{
    ShapeDef def;
    fillShapeParameters(planeSettings, def, "plugins/libraytracer_shape_plane.so");
    return def;
}

ShapeDef Parser::parseInfiniteCylinder(const libconfig::Setting& cylinderSettings)
{
    ShapeDef def;
    fillShapeParameters(cylinderSettings, def, "plugins/libraytracer_shape_infinite_cylinder.so");
    return def;
}

ShapeDef Parser::parseCylinder(const libconfig::Setting& cylinderSettings)
{
    ShapeDef def;
    fillShapeParameters(cylinderSettings, def, "plugins/libraytracer_shape_cylinder.so");
    return def;
}

ShapeDef Parser::parseInfiniteCone(const libconfig::Setting& coneSettings)
{
    ShapeDef def;
    fillShapeParameters(coneSettings, def, "plugins/libraytracer_shape_infinite_cone.so");
    return def;
}

ShapeDef Parser::parseCone(const libconfig::Setting& coneSettings)
{
    ShapeDef def;
    fillShapeParameters(coneSettings, def, "plugins/libraytracer_shape_cone.so");
    return def;
}

ShapeDef Parser::parseTorus(const libconfig::Setting& torusSettings)
{
    ShapeDef def;
    fillShapeParameters(torusSettings, def, "plugins/libraytracer_shape_torus.so");
    return def;
}

ShapeDef Parser::parseTangleCube(const libconfig::Setting& tangleCubeSettings)
{
    ShapeDef def;
    fillShapeParameters(tangleCubeSettings, def, "plugins/libraytracer_shape_tanglecube.so");
    return def;
}

Math::Point3D Parser::setPosition(const libconfig::Setting& settings)
{
    double x = 0.0, y = 0.0, z = 0.0;
    if (settings.exists("position")) {
        const auto& pos = settings["position"];
        pos.lookupValue("x", x);
        pos.lookupValue("y", y);
        pos.lookupValue("z", z);
    }
    return Math::Point3D(x, y, z);
}

Math::Vector3D Parser::setVector(const libconfig::Setting& settings, double defaultX, double defaultY, double defaultZ)
{
    double x = defaultX, y = defaultY, z = defaultZ;
    settings.lookupValue("x", x);
    settings.lookupValue("y", y);
    settings.lookupValue("z", z);
    return Math::Vector3D(x, y, z);
}

Color Parser::setColor(const libconfig::Setting& settings)
{
    double r = 0.0, g = 0.0, b = 0.0, a = 255.0;
    Material material;

    if (settings.exists("color")) {
        const auto& color = settings["color"];
        color.lookupValue("r", r);
        color.lookupValue("g", g);
        color.lookupValue("b", b);
        color.lookupValue("a", a);
    }

    if (settings.exists("material")) {
        int materialType = RayTracer::MaterialType::PLAIN;
        std::string materialTypeStr;

        if (settings.lookupValue("material", materialTypeStr)) {
            try {
                materialType = this->_materialMap.at(materialTypeStr);
            } catch (std::out_of_range()) {
                materialType = RayTracer::MaterialType::PLAIN;
            }
        } else {
            settings.lookupValue("material", materialType);
        }

        switch (materialType) {
            case MIRROR:
                material = Material::Mirror();
                break;
            case GLASS: {
                material = Material::Glass();
                break;
            }
            case CUSTOM: {
                std::string asset = "./assets/world.png";
                settings.lookupValue("texture", asset);
                material = Material::Custom(asset);
                break;
            }
            default:
                material = Material();
                break;
        }
    }

    return Color(r, g, b, a, material);
}

void Parser::fillShapeParameters(const libconfig::Setting& settings, ShapeDef& def, const std::string& path)
{
    def.path = path;
    def.params.origin = setPosition(settings);

    if (settings.exists("direction"))
        def.params.direction = setVector(settings["direction"], 1.0, 0.0, 0.0);

    if (settings.exists("normal"))
        def.params.normal = setVector(settings["normal"], 0.0, 1.0, 0.0);

    if (settings.exists("scale"))
        def.params.scale = setVector(settings["scale"], 1.0, 1.0, 1.0);

    def.params.color = setColor(settings);
}

std::unique_ptr<AmbientLight> Parser::parseAmbientLight(const libconfig::Setting& lightSettings)
{
    double intensity = 0.0;
    lightSettings.lookupValue("intensity", intensity);
    Color color = setColor(lightSettings);
    return std::make_unique<AmbientLight>(intensity, color);
}

std::unique_ptr<DirectLight> Parser::parseDirectLight(const libconfig::Setting& lightSettings)
{
    double intensity = 0.0;
    lightSettings.lookupValue("intensity", intensity);
    Color color = setColor(lightSettings);
    Math::Point3D origin = setPosition(lightSettings);

    double radius = 0.0;
    lightSettings.lookupValue("radius", radius);

    return std::make_unique<DirectLight>(intensity, color, origin, radius);
}

std::unique_ptr<PointLight> Parser::parsePointLight(const libconfig::Setting& lightSettings)
{
    double intensity = 0.0;
    lightSettings.lookupValue("intensity", intensity);
    Color color = setColor(lightSettings);
    Math::Point3D origin = setPosition(lightSettings);

    double radius = 0.0;
    lightSettings.lookupValue("radius", radius);

    return std::make_unique<PointLight>(intensity, color, origin, radius);
}
