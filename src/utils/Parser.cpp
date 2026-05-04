/*
** EPITECH PROJECT, 2026
** Quentin
** File description:
** Parser
*/

#include "Parser.hpp"
#include <iostream>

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

        if (primitives.exists("cones")) {
            const libconfig::Setting& cones = primitives["cones"];
            for (int i = 0; i < cones.getLength(); ++i)
                scene.shapeDefs.push_back(parseCone(cones[i]));
        }

        if (primitives.exists("torus")) {
            const libconfig::Setting& torus = primitives["torus"];
            for (int i = 0; i < torus.getLength(); ++i)
                scene.shapeDefs.push_back(parseTorus(torus[i]));
        }
    }

    if (this->_config.exists("lights")){
        const libconfig::Setting& lights = this->_config.lookup("lights");
        if (lights.exists("ambient")) {
            scene.lights.push_back(parseAmbientLight(lights["ambient"]));
        }
        if (lights.exists("direct")) {
            const libconfig::Setting& points = lights["direct"];
            for (int i = 0; i < points.getLength(); ++i)
                scene.lights.push_back(parseDirectLight(points[i]));
        }
    }

    return scene;
}

std::unique_ptr<Camera> Parser::parseCamera(const libconfig::Setting& cameraSettings)
{
    double pos_x = 0.0, pos_y = 0.0, pos_z = 0.0;
    double rot_x = 0.0, rot_y = 0.0, rot_z = 0.0;
    double fov = 0.0;
    double aspectRatio = 0.0;

    if (cameraSettings.exists("position")) {
        const libconfig::Setting& pos = cameraSettings["position"];
        pos.lookupValue("x", pos_x);
        pos.lookupValue("y", pos_y);
        pos.lookupValue("z", pos_z);
    }

    Math::Point3D origin(pos_x, pos_y, pos_z);

    if (cameraSettings.exists("rotation")) {
        const auto& rot = cameraSettings["rotation"];
        rot.lookupValue("x", rot_x);
        rot.lookupValue("y", rot_y);
        rot.lookupValue("z", rot_z);
    }

    Math::Vector3D rotation(rot_x, rot_y, rot_z);

    cameraSettings.lookupValue("fieldOfView", fov);

    if (cameraSettings.exists("resolution")) {
        const auto& res = cameraSettings["resolution"];
        double width = 0, height = 1;
        res.lookupValue("width", width);
        res.lookupValue("height", height);
        if (height != 0)
            aspectRatio = width / height;
    }

    std::cout << "Creating camera with: " << pos_x << ", " << pos_y << ", " << pos_z << std::endl;
    return std::make_unique<Camera>(origin, rotation, fov, aspectRatio);
}

ShapeDef Parser::parseSphere(const libconfig::Setting& sphereSettings)
{
    double pos_x = 0.0, pos_y = 0.0, pos_z = 0.0;
    double radius = 0.0;
    double r = 0.0, g = 0.0, b = 0.0, a = 255;
    int material = PLAIN;
    double axis_x_x = 1.0, axis_x_y = 0.0, axis_x_z = 0.0;
    double axis_y_x = 0.0, axis_y_y = 1.0, axis_y_z = 0.0;
    double axis_z_x = 1.0, axis_z_y = 1.0, axis_z_z = 1.0;

    if (sphereSettings.exists("position")) {
        const auto& pos = sphereSettings["position"];
        pos.lookupValue("x", pos_x);
        pos.lookupValue("y", pos_y);
        pos.lookupValue("z", pos_z);
    }

    Math::Point3D origin(pos_x, pos_y, pos_z);

    if (sphereSettings.exists("axis_x")) {
        const auto& axis_x = sphereSettings["axis_x"];
        axis_x.lookupValue("x", axis_x_x);
        axis_x.lookupValue("y", axis_x_y);
        axis_x.lookupValue("z", axis_x_z);
    }

    Math::Vector3D direction(axis_x_x, axis_x_y, axis_x_z);

    if (sphereSettings.exists("axis_y")) {
        const auto& axis_y = sphereSettings["axis_y"];
        axis_y.lookupValue("x", axis_y_x);
        axis_y.lookupValue("y", axis_y_y);
        axis_y.lookupValue("z", axis_y_z);
    }

    Math::Vector3D normal(axis_y_x, axis_y_y, axis_y_z);

    if (sphereSettings.exists("axis_z")) {
        const auto& axis_z = sphereSettings["axis_z"];
        axis_z.lookupValue("x", axis_z_x);
        axis_z.lookupValue("y", axis_z_y);
        axis_z.lookupValue("z", axis_z_z);
    }

    Math::Vector3D scale(axis_z_x, axis_z_y, axis_z_z);

    if (sphereSettings.exists("color")) {
        const auto& color = sphereSettings["color"];
        color.lookupValue("r", r);
        color.lookupValue("g", g);
        color.lookupValue("b", b);
        color.lookupValue("a", a);
    }
    
    if (sphereSettings.exists("material")) {
        sphereSettings.lookupValue("material", material);
        if (material != PLAIN && material != MIRROR)
            material = PLAIN;
    }

    Color color(r, g, b, a, (MaterialType)material);

    sphereSettings.lookupValue("radius", radius);

    ShapeDef def;
    def.path = "plugins/libraytracer_shape_sphere.so";
    def.params.origin = origin;
    def.params.direction = direction;
    def.params.normal = normal;
    def.params.scale = scale;
    def.params.color = color;
    def.params.radius = radius;

    return def;
}

ShapeDef Parser::parsePlane(const libconfig::Setting& planeSettings)
{
    double pos_x = 0.0, pos_y = 0.0, pos_z = 0.0;
    double r = 0.0, g = 0.0, b = 0.0, a = 255;
    int material = PLAIN;
    double axis_x_x = 1.0, axis_x_y = 0.0, axis_x_z = 0.0;
    double axis_y_x = 0.0, axis_y_y = 1.0, axis_y_z = 0.0;
    double axis_z_x = 1.0, axis_z_y = 1.0, axis_z_z = 1.0;

    if (planeSettings.exists("position")) {
        const auto& pos = planeSettings["position"];
        pos.lookupValue("x", pos_x);
        pos.lookupValue("y", pos_y);
        pos.lookupValue("z", pos_z);
    }

    Math::Point3D origin(pos_x, pos_y, pos_z);

    if (planeSettings.exists("axis_x")) {
        const auto& axis_x = planeSettings["axis_x"];
        axis_x.lookupValue("x", axis_x_x);
        axis_x.lookupValue("y", axis_x_y);
        axis_x.lookupValue("z", axis_x_z);
    }

    Math::Vector3D direction(axis_x_x, axis_x_y, axis_x_z);

    if (planeSettings.exists("axis_y")) {
        const auto& axis_y = planeSettings["axis_y"];
        axis_y.lookupValue("x", axis_y_x);
        axis_y.lookupValue("y", axis_y_y);
        axis_y.lookupValue("z", axis_y_z);
    }

    Math::Vector3D normal(axis_y_x, axis_y_y, axis_y_z);

    if (planeSettings.exists("axis_z")) {
        const auto& axis_z = planeSettings["axis_z"];
        axis_z.lookupValue("x", axis_z_x);
        axis_z.lookupValue("y", axis_z_y);
        axis_z.lookupValue("z", axis_z_z);
    }

    Math::Vector3D scale(axis_z_x, axis_z_y, axis_z_z);
    
    if (planeSettings.exists("color")) {
        const auto& color = planeSettings["color"];
        color.lookupValue("r", r);
        color.lookupValue("g", g);
        color.lookupValue("b", b);
        color.lookupValue("a", a);
    }

    if (planeSettings.exists("material")) {
        material = planeSettings["material"];
        if (material != PLAIN && material != MIRROR)
            material = PLAIN;
    }

    Color color(r, g, b, a, (MaterialType)material);

    ShapeDef def;
    def.path = "plugins/libraytracer_shape_plane.so";
    def.params.origin = origin;
    def.params.direction = direction;
    def.params.normal = normal;
    def.params.scale = scale;
    def.params.color = color;

    return def;
}

ShapeDef Parser::parseCylinder(const libconfig::Setting& cylinderSettings)
{
    double pos_x = 0.0, pos_y = 0.0, pos_z = 0.0;
    double radius = 0.0, height = 0.0;
    double r = 0.0, g = 0.0, b = 0.0, a = 255;
    int material = PLAIN;
    double axis_x_x = 1.0, axis_x_y = 0.0, axis_x_z = 0.0;
    double axis_y_x = 0.0, axis_y_y = 1.0, axis_y_z = 0.0;
    double axis_z_x = 1.0, axis_z_y = 1.0, axis_z_z = 1.0;

    if (cylinderSettings.exists("position")) {
        const auto& pos = cylinderSettings["position"];
        pos.lookupValue("x", pos_x);
        pos.lookupValue("y", pos_y);
        pos.lookupValue("z", pos_z);
    }

    Math::Point3D origin(pos_x, pos_y, pos_z);

    if (cylinderSettings.exists("axis_x")) {
        const auto& axis_x = cylinderSettings["axis_x"];
        axis_x.lookupValue("x", axis_x_x);
        axis_x.lookupValue("y", axis_x_y);
        axis_x.lookupValue("z", axis_x_z);
    }

    Math::Vector3D direction(axis_x_x, axis_x_y, axis_x_z);

    if (cylinderSettings.exists("axis_y")) {
        const auto& axis_y = cylinderSettings["axis_y"];
        axis_y.lookupValue("x", axis_y_x);
        axis_y.lookupValue("y", axis_y_y);
        axis_y.lookupValue("z", axis_y_z);
    }

    Math::Vector3D normal(axis_y_x, axis_y_y, axis_y_z);

    if (cylinderSettings.exists("axis_z")) {
        const auto& axis_z = cylinderSettings["axis_z"];
        axis_z.lookupValue("x", axis_z_x);
        axis_z.lookupValue("y", axis_z_y);
        axis_z.lookupValue("z", axis_z_z);
    }

    Math::Vector3D scale(axis_z_x, axis_z_y, axis_z_z);

    if (cylinderSettings.exists("color")) {
        const auto& color = cylinderSettings["color"];
        color.lookupValue("r", r);
        color.lookupValue("g", g);
        color.lookupValue("b", b);
        color.lookupValue("a", a);
    }

    if (cylinderSettings.exists("material")) {
        cylinderSettings.lookupValue("material", material);
        if (material != PLAIN && material != MIRROR)
            material = PLAIN;
    }

    Color color(r, g, b, a, (MaterialType)material);

    cylinderSettings.lookupValue("radius", radius);
    cylinderSettings.lookupValue("height", height);

    ShapeDef def;
    def.path = "plugins/libraytracer_shape_cylinder.so";
    def.params.origin = origin;
    def.params.direction = direction;
    def.params.normal = normal;
    def.params.scale = scale;
    def.params.color = color;
    def.params.radius = radius;
    def.params.height = height;

    return def;
}

ShapeDef Parser::parseCone(const libconfig::Setting& coneSettings)
{
    double pos_x = 0.0, pos_y = 0.0, pos_z = 0.0;
    double radius = 0.0, height = 0.0;
    double r = 0.0, g = 0.0, b = 0.0, a = 255;
    int material = PLAIN;
    double axis_x_x = 1.0, axis_x_y = 0.0, axis_x_z = 0.0;
    double axis_y_x = 0.0, axis_y_y = 1.0, axis_y_z = 0.0;
    double axis_z_x = 1.0, axis_z_y = 1.0, axis_z_z = 1.0;

    if (coneSettings.exists("position")) {
        const auto& pos = coneSettings["position"];
        pos.lookupValue("x", pos_x);
        pos.lookupValue("y", pos_y);
        pos.lookupValue("z", pos_z);
    }

    Math::Point3D origin(pos_x, pos_y, pos_z);

    if (coneSettings.exists("axis_x")) {
        const auto& axis_x = coneSettings["axis_x"];
        axis_x.lookupValue("x", axis_x_x);
        axis_x.lookupValue("y", axis_x_y);
        axis_x.lookupValue("z", axis_x_z);
    }

    Math::Vector3D direction(axis_x_x, axis_x_y, axis_x_z);

    if (coneSettings.exists("axis_y")) {
        const auto& axis_y = coneSettings["axis_y"];
        axis_y.lookupValue("x", axis_y_x);
        axis_y.lookupValue("y", axis_y_y);
        axis_y.lookupValue("z", axis_y_z);
    }

    Math::Vector3D normal(axis_y_x, axis_y_y, axis_y_z);

    if (coneSettings.exists("axis_z")) {
        const auto& axis_z = coneSettings["axis_z"];
        axis_z.lookupValue("x", axis_z_x);
        axis_z.lookupValue("y", axis_z_y);
        axis_z.lookupValue("z", axis_z_z);
    }

    Math::Vector3D scale(axis_z_x, axis_z_y, axis_z_z);

    if (coneSettings.exists("color")) {
        const auto& color = coneSettings["color"];
        color.lookupValue("r", r);
        color.lookupValue("g", g);
        color.lookupValue("b", b);
        color.lookupValue("a", a);
    }

    if (coneSettings.exists("material")) {
        coneSettings.lookupValue("material", material);
        if (material != PLAIN && material != MIRROR)
            material = PLAIN;
    }

    Color color(r, g, b, a, (MaterialType)material);

    coneSettings.lookupValue("radius", radius);
    coneSettings.lookupValue("height", height);

    ShapeDef def;
    def.path = "plugins/libraytracer_shape_infinite_cone.so";
    def.params.origin = origin;
    def.params.direction = direction;
    def.params.normal = normal;
    def.params.scale = scale;
    def.params.color = color;
    def.params.radius = radius;
    def.params.height = height;

    return def;
}

ShapeDef Parser::parseTorus(const libconfig::Setting& torusSettings)
{
    double pos_x = 0.0, pos_y = 0.0, pos_z = 0.0;
    double radius = 0.0, height = 0.0, width = 0.0;
    double r = 0.0, g = 0.0, b = 0.0, a = 255;
    int material = PLAIN;
    double axis_x_x = 1.0, axis_x_y = 0.0, axis_x_z = 0.0;
    double axis_y_x = 0.0, axis_y_y = 1.0, axis_y_z = 0.0;
    double axis_z_x = 1.0, axis_z_y = 1.0, axis_z_z = 1.0;

    if (torusSettings.exists("position")) {
        const auto& pos = torusSettings["position"];
        pos.lookupValue("x", pos_x);
        pos.lookupValue("y", pos_y);
        pos.lookupValue("z", pos_z);
    }

    Math::Point3D origin(pos_x, pos_y, pos_z);

    if (torusSettings.exists("axis_x")) {
        const auto& axis_x = torusSettings["axis_x"];
        axis_x.lookupValue("x", axis_x_x);
        axis_x.lookupValue("y", axis_x_y);
        axis_x.lookupValue("z", axis_x_z);
    }

    Math::Vector3D direction(axis_x_x, axis_x_y, axis_x_z);

    if (torusSettings.exists("axis_y")) {
        const auto& axis_y = torusSettings["axis_y"];
        axis_y.lookupValue("x", axis_y_x);
        axis_y.lookupValue("y", axis_y_y);
        axis_y.lookupValue("z", axis_y_z);
    }

    Math::Vector3D normal(axis_y_x, axis_y_y, axis_y_z);

    if (torusSettings.exists("axis_z")) {
        const auto& axis_z = torusSettings["axis_z"];
        axis_z.lookupValue("x", axis_z_x);
        axis_z.lookupValue("y", axis_z_y);
        axis_z.lookupValue("z", axis_z_z);
    }

    Math::Vector3D scale(axis_z_x, axis_z_y, axis_z_z);

    if (torusSettings.exists("color")) {
        const auto& color = torusSettings["color"];
        color.lookupValue("r", r);
        color.lookupValue("g", g);
        color.lookupValue("b", b);
        color.lookupValue("a", a);
    }

    if (torusSettings.exists("material")) {
        torusSettings.lookupValue("material", material);
        if (material != PLAIN && material != MIRROR)
            material = PLAIN;
    }

    Color color(r, g, b, a, (MaterialType)material);

    torusSettings.lookupValue("radius", radius);
    torusSettings.lookupValue("height", height);
    torusSettings.lookupValue("width", width);

    ShapeDef def;
    def.path = "plugins/libraytracer_shape_torus.so";
    def.params.origin = origin;
    def.params.direction = direction;
    def.params.normal = normal;
    def.params.scale = scale;
    def.params.color = color;
    def.params.radius = radius;
    def.params.height = height;
    def.params.width = width;

    return def;
}

std::unique_ptr<AmbientLight> Parser::parseAmbientLight(const libconfig::Setting& lightSettings)
{
    double intensity = 0.0;
    double r = 0.0, g = 0.0, b = 0.0, a = 255;
    int material = PLAIN;

    lightSettings.lookupValue("intensity", intensity);

    if (lightSettings.exists("color")) {
        const auto& color = lightSettings["color"];
        color.lookupValue("r", r);
        color.lookupValue("g", g);
        color.lookupValue("b", b);
        color.lookupValue("a", a);
    }

    if (lightSettings.exists("material")) {
        lightSettings.lookupValue("material", material);
        if (material != PLAIN && material != MIRROR)
            material = PLAIN;
    }

    Color color(r, g, b, a, (MaterialType)material);

    return std::make_unique<AmbientLight>(intensity, color);
}

std::unique_ptr<DirectLight> Parser::parseDirectLight(const libconfig::Setting& lightSettings)
{
    double intensity = 0.0;
    double pos_x = 0.0, pos_y = 0.0, pos_z = 0.0;
    double r = 0.0, g = 0.0, b = 0.0, a = 255;
    double radius = 0.0;
    int material = PLAIN;

    lightSettings.lookupValue("intensity", intensity);

    if (lightSettings.exists("color")) {
        const auto& color = lightSettings["color"];
        color.lookupValue("r", r);
        color.lookupValue("g", g);
        color.lookupValue("b", b);
        color.lookupValue("a", a);
    }

    if (lightSettings.exists("material")) {
        lightSettings.lookupValue("material", material);
        if (material != PLAIN && material != MIRROR)
            material = PLAIN;
    }
    
    Color color(r, g, b, a, (MaterialType)material);

    if (lightSettings.exists("position")) {
        const auto& pos = lightSettings["position"];
        pos.lookupValue("x", pos_x);
        pos.lookupValue("y", pos_y);
        pos.lookupValue("z", pos_z);
    }

    Math::Point3D origin(pos_x, pos_y, pos_z);

    lightSettings.lookupValue("radius", radius);

    return std::make_unique<DirectLight>(intensity, color, origin, radius);
}
