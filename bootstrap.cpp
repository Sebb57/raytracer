#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <cmath>
#include <memory>
#include <vector>
#include <SFML/Graphics.hpp>

namespace math {
    class Vector3d {
    public:
        Vector3d() : _x(0.0), _y(0.0), _z(0.0) {}
        Vector3d(double x, double y, double z) : _x(x), _y(y), _z(z) {}
        ~Vector3d() = default;

        double _x;
        double _y;
        double _z;

        double lenght() const { return std::sqrt(_x * _x + _y * _y + _z * _z); }
        double dot(const Vector3d& vec) const { return _x * vec._x + _y * vec._y + _z * vec._z; }
        Vector3d operator+(const Vector3d& vec) const { return Vector3d(_x + vec._x, _y + vec._y, _z + vec._z); }
        Vector3d& operator+=(const Vector3d& vec) {
            _x += vec._x;
            _y += vec._y;
            _z += vec._z;
            return *this;
        }
        Vector3d operator-(const Vector3d& vec) const { return Vector3d(_x - vec._x, _y - vec._y, _z - vec._z); }
        Vector3d& operator-=(const Vector3d& vec) {
            _x -= vec._x;
            _y -= vec._y;
            _z -= vec._z;
            return *this;
        }
        Vector3d operator*(const Vector3d& vec) const { return Vector3d(_x * vec._x, _y * vec._y, _z * vec._z); }
        Vector3d& operator*=(const Vector3d& vec) {
            _x *= vec._x;
            _y *= vec._y;
            _z *= vec._z;
            return *this;
        }
        Vector3d operator/(const Vector3d& vec) const { return Vector3d(_x / vec._x, _y / vec._y, _z / vec._z); }
        Vector3d& operator/=(const Vector3d& vec) {
            _x /= vec._x;
            _y /= vec._y;
            _z /= vec._z;
            return *this;
        }
        Vector3d operator*(double s) const { return Vector3d(_x * s, _y * s, _z * s); }
        Vector3d& operator*=(double s) {
            _x *= s;
            _y *= s;
            _z *= s;
            return *this;
        }
        Vector3d operator/(double s) const { return Vector3d(_x / s, _y / s, _z / s); }
        Vector3d& operator/=(double s) {
            _x /= s;
            _y /= s;
            _z /= s;
            return *this;
        }
    };

    class Point3d {
    public:
        Point3d() : _x(0.0), _y(0.0), _z(0.0) {}
        Point3d(double x, double y, double z) : _x(x), _y(y), _z(z) {}
        ~Point3d() = default;

        double _x;
        double _y;
        double _z;

        Point3d operator+(const Vector3d& vec) const { return Point3d(_x + vec._x, _y + vec._y, _z + vec._z); }
        Point3d& operator+=(const Vector3d& vec) {
            _x += vec._x;
            _y += vec._y;
            _z += vec._z;
            return *this;
        }
        Point3d operator-(const Vector3d& vec) const { return Point3d(_x - vec._x, _y - vec._y, _z - vec._z); }
        Vector3d operator-(const Point3d& p) const { return Vector3d(_x - p._x, _y - p._y, _z - p._z); }
        Point3d& operator-=(const Vector3d& vec) {
            _x -= vec._x;
            _y -= vec._y;
            _z -= vec._z;
            return *this;
        }
    };
}

namespace RayTracer {
    math::Vector3d normalize(const math::Vector3d& v)
    {
        double len = v.lenght();

        if (len == 0.0)
            return math::Vector3d(0.0, 0.0, 0.0);
        return math::Vector3d(v._x / len, v._y / len, v._z / len);
    }

    double toRadians(double angle)
    {
        return angle * M_PI / 180.0;
    }

    math::Vector3d rotateX(const math::Vector3d& vec, double angle)
    {
        double rad = toRadians(angle);
        double c = std::cos(rad);
        double s = std::sin(rad);

        return math::Vector3d(vec._x, vec._y * c - vec._z * s, vec._y * s + vec._z * c);
    }

    math::Vector3d rotateY(const math::Vector3d& vec, double angle)
    {
        double rad = toRadians(angle);
        double c = std::cos(rad);
        double s = std::sin(rad);

        return math::Vector3d(vec._x * c + vec._z * s, vec._y, -vec._x * s + vec._z * c);
    }

    math::Vector3d rotateZ(const math::Vector3d& vec, double angle)
    {
        double rad = toRadians(angle);
        double c = std::cos(rad);
        double s = std::sin(rad);

        return math::Vector3d(vec._x * c - vec._y * s, vec._x * s + vec._y * c, vec._z);
    }

    math::Vector3d rotate(const math::Vector3d& vec, const math::Vector3d& rotation)
    {
        math::Vector3d out = rotateX(vec, rotation._x);

        out = rotateY(out, rotation._y);
        out = rotateZ(out, rotation._z);
        return out;
    }

    math::Vector3d mixColor(const math::Vector3d& left, const math::Vector3d& right)
    {
        return math::Vector3d(
            left._x * right._x / 255.0,
            left._y * right._y / 255.0,
            left._z * right._z / 255.0
        );
    }

    struct HitRecord {
        math::Point3d point;
        math::Vector3d normal;
        math::Vector3d color;
        double t;
    };

    class Ray {
    public:
        Ray(math::Point3d origin, math::Vector3d direction) : _origin(origin), _direction(normalize(direction)) {}

        math::Point3d _origin;
        math::Vector3d _direction;
        math::Point3d at(double t) const { return _origin + (_direction * t); }
    };

    class IShape {
    public:
        virtual ~IShape() = default;
        virtual bool intersect(const Ray& ray, HitRecord& rec) const = 0;
    };

    class AShape : public IShape {
    public:
        AShape() : _x(0), _y(0), _z(0), _color(255, 255, 255) {}
        AShape(double x, double y, double z, const math::Vector3d& color) : _x(x), _y(y), _z(z), _origin(x, y, z), _color(color) {}
        virtual ~AShape() = default;

    protected:
        double _x;
        double _y;
        double _z;
        math::Point3d _origin;
        math::Vector3d _color;
    };

    class Sphere : public AShape {
    public:
        Sphere(double x, double y, double z, double r, const math::Vector3d& color) : AShape(x, y, z, color), _radius(r) {}

        double _radius;

        bool intersect(const Ray& ray, HitRecord& rec) const override {
            math::Vector3d oc = ray._origin - _origin;
            double a = ray._direction.dot(ray._direction);
            double b = 2.0 * oc.dot(ray._direction);
            double c = oc.dot(oc) - _radius * _radius;
            double discriminant = b * b - 4 * a * c;

            if (discriminant < 0)
                return false;
            double sqrtDiscriminant = std::sqrt(discriminant);
            double t = (-b - sqrtDiscriminant) / (2 * a);

            if (t < 0)
                t = (-b + sqrtDiscriminant) / (2 * a);
            if (t < 0)
                return false;
            rec.t = t;
            rec.point = ray.at(t);
            rec.normal = normalize(rec.point - _origin);
            rec.color = _color;
            return true;
        }
    };

    class Plane : public AShape {
    public:
        Plane(math::Point3d p, math::Vector3d n, const math::Vector3d& color) : _point(p), _normal(normalize(n)), _color(color) {}

        math::Point3d _point;
        math::Vector3d _normal;
        math::Vector3d _color;

        bool intersect(const Ray& ray, HitRecord& rec) const override
        {
            double denom = _normal.dot(ray._direction);

            if (std::abs(denom) < 1e-6)
                return false;
            math::Vector3d p0l0 = _point - ray._origin;
            double t = p0l0.dot(_normal) / denom;

            if (t < 0)
                return false;
            rec.t = t;
            rec.point = ray.at(t);
            rec.normal = _normal;
            rec.color = _color;
            return true;
        }
    };

    class DirectLight {
    public:
        DirectLight(math::Point3d pos, double intensity, const math::Vector3d& color) : _pos(pos), _intensity(intensity), _color(color) {}

        math::Point3d _pos;
        double _intensity;
        math::Vector3d _color;
    };

    class AmbientLight {
    public:
        AmbientLight(double intensity, const math::Vector3d& color) : _intensity(intensity), _color(color) {}

        double _intensity;
        math::Vector3d _color;
    };

    class Camera {
    public:
        Camera() : _origin(0.0, 0.0, 0.0), _rotation(0.0, 0.0, 0.0), _fov(60.0), _aspectRatio(1.0) {}
        Camera(math::Point3d origin, math::Vector3d rotation, double fov, double aspectRatio) : _origin(origin), _rotation(rotation), _fov(fov), _aspectRatio(aspectRatio) {}

        math::Point3d _origin;
        math::Vector3d _rotation;
        double _fov;
        double _aspectRatio;

        Ray ray(double u, double v) const {
            double scale = std::tan(toRadians(_fov) / 2.0);
            double px = (2.0 * u - 1.0) * _aspectRatio * scale;
            double py = (1.0 - 2.0 * v) * scale;
            math::Vector3d direction(px, py, -1.0);

            direction = rotate(direction, _rotation);
            return Ray(_origin, direction);
        }
    };

    double computeLighting(const HitRecord& hit, const DirectLight& light) {
        math::Vector3d L = light._pos - hit.point;
        double len = L.lenght();

        if (len == 0.0)
            return 0.0;
        L /= len;
        double nDotL = hit.normal.dot(L);

        if (nDotL < 0.0)
            nDotL = 0.0;
        return light._intensity * nDotL;
    }

    math::Vector3d shade(const HitRecord& hit, const AmbientLight& ambient, const std::vector<std::unique_ptr<DirectLight>>& lights) {
        math::Vector3d color = mixColor(hit.color, ambient._color) * ambient._intensity;

        for (const auto& light : lights)
            color += mixColor(hit.color, light->_color) * computeLighting(hit, *light);
        return color;
    }

    sf::Uint8 clamp(double value) {
        if (value < 0.0)
            return 0;
        if (value > 255.0)
            return 255;
        return static_cast<sf::Uint8>(value);
    }
}

int main()
{
    const int width = 800;
    const int height = 800;
    sf::RenderWindow window(sf::VideoMode(width, height), "Raytracer");

    RayTracer::Camera cam(
        math::Point3d(0.0, 0.2, 1.5),
        math::Vector3d(-6.0, 18.0, 0.0),
        80.0,
        static_cast<double>(width) / static_cast<double>(height)
    );
    RayTracer::AmbientLight ambient(0.22, math::Vector3d(170, 190, 255));
    std::vector<std::unique_ptr<RayTracer::IShape>> scene;
    std::vector<std::unique_ptr<RayTracer::DirectLight>> lights;

    scene.push_back(std::make_unique<RayTracer::Sphere>(-1.2, 0.0, -3.0, 0.7, math::Vector3d(255, 140, 120)));
    scene.push_back(std::make_unique<RayTracer::Sphere>(0.0, -0.3, -4.3, 0.7, math::Vector3d(120, 180, 255)));
    scene.push_back(std::make_unique<RayTracer::Sphere>(0.0, 2.6, -4.3, 2.0, math::Vector3d(255, 0, 255)));
    scene.push_back(std::make_unique<RayTracer::Plane>(math::Point3d(0.0, -1.0, 0.0), math::Vector3d(0.0, 1.0, 0.0), math::Vector3d(220, 215, 200)));

    lights.push_back(std::make_unique<RayTracer::DirectLight>(math::Point3d(5.0, 5.0, 2.0), 1.0, math::Vector3d(255, 210, 170)));

    sf::Image image;
    image.create(width, height, sf::Color::Black);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double u = static_cast<double>(x) / static_cast<double>(width - 1);
            double v = static_cast<double>(y) / static_cast<double>(height - 1);
            RayTracer::Ray ray = cam.ray(u, v);
            RayTracer::HitRecord closest;
            double closestT = 1e30;
            bool hitSomething = false;

            for (const auto& shape : scene) {
                RayTracer::HitRecord rec;

                if (shape->intersect(ray, rec) && rec.t < closestT) {
                    closestT = rec.t;
                    closest = rec;
                    hitSomething = true;
                }
            }
            if (!hitSomething)
                continue;
            math::Vector3d color = RayTracer::shade(closest, ambient, lights);

            image.setPixel(
                x,
                height - y - 1,
                sf::Color(RayTracer::clamp(color._x), RayTracer::clamp(color._y), RayTracer::clamp(color._z))
            );
        }
    }
    sf::Texture texture;
    texture.loadFromImage(image);
    sf::Sprite sprite(texture);
    while (window.isOpen()) {
        sf::Event event;

        while (window.pollEvent(event))
            if (event.type == sf::Event::Closed || (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Q))
                window.close();
        window.clear();
        window.draw(sprite);
        window.display();
    }
    return 0;
}
