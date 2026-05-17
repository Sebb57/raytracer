# Raytracer – Plugin System Documentation

This document explains how to implement a new shape plugin for the raytracer engine.

---

## 1. Overview

The raytracer uses a **dynamic plugin architecture** for shapes.
Each shape is compiled as a **shared library (`.so`)** loaded at runtime via `dlopen`.

All shapes must implement a common interface defined in the core engine and expose two C-style entry points:

* `type()` → identifies the plugin category
* `create()` → instantiates the shape

This design allows the engine to remain **fully extensible without recompilation** when adding new geometry.

---

## 2. Required structure of a plugin

A valid shape plugin must:

* Inherit from `RayTracer::IShape`
* Implement the required virtual methods (notably `hits()` and `boundingBox()`)
* Expose a C ABI factory interface (`extern "C"`)
* Be compiled as a **shared library**
* Be linked against `raytracer_shape_common`

---

## 3. Minimal plugin template

```cpp
extern "C" {

std::size_t type()
{
    return TYPE_SHAPE;
}

RayTracer::IShape* create(const RayTracer::ShapeParameters& parameters)
{
    return new YourShape(
        parameters.origin,
        parameters.color,
        parameters.direction,
        parameters.scale
    );
}

}
```

---

## 4. Shape implementation requirements

### Core function: `hits`

Each shape must implement:

```cpp
bool hits(const Ray& ray, double tMin, double tMax, HitRecord& rec) const;
```

This function is responsible for:

* Ray/geometry intersection
* Writing hit information (`rec`)
* Returning whether the ray intersects the shape

Both infinite and finite shapes follow the same structure:

* Compute intersection
* Validate `t` range
* Fill `HitRecord`
* Return closest valid hit

---

## 5. Infinite vs finite shapes

The engine supports both types:

### Infinite shapes

Example: `InfiniteCone`

* No bounding box (`std::nullopt`)
* No clipping in space
* Pure mathematical surface intersection only

```cpp
std::optional<AABB> boundingBox() const
{
    return std::nullopt;
}
```

### Finite shapes

Example: `Cone`

* Must include spatial limits (height, caps, etc.)
* Must return a valid AABB for BVH optimization

```cpp
std::optional<AABB> boundingBox() const
```

Finite shapes must also:

* Clamp intersections to geometry bounds
* Optionally handle caps (disk intersections, etc.)

---

## 6. Build system integration (CMake)

Each plugin is compiled as a shared library:

```cmake
add_library(raytracer_shape_name SHARED
    src/RayTracer/Shapes/Name.cpp
)
```

Then linked and configured automatically:

```cmake
target_link_libraries(raytracer_shape_name PRIVATE raytracer_shape_common)
set_target_properties(raytracer_shape_name PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/plugins
)
```

### Important constraint

The library name **must follow this pattern**:

```
raytracer_shape_<shape_name>
```

Example:

* `raytracer_shape_cone`
* `raytracer_shape_sphere`

This name is used by the engine for plugin discovery.

---

## 7. GUI integration (IMPORTANT)

To make a shape appear in the GUI creation panel, you must also provide an **icon/image asset**.

### Rule

Each plugin must include an image named exactly like the plugin:

```
plugins/<plugin_name>.png
```

Example:

```
plugins/raytracer_shape_cone.png
plugins/raytracer_shape_sphere.png
```

### Why this is required

The GUI system:

* Automatically scans plugin names from the build output
* Matches them with images in `plugins/`
* Displays them in the creation panel

If the image is missing:

* The shape will still load in the engine
* But it will **not appear correctly in the GUI**

---

## 8. Runtime loading

At runtime, the engine:

1. Loads all `.so` files from `plugins/`
2. Resolves `type()` and `create()`
3. Registers the shape in the engine
4. Displays it in the GUI (if image exists)

---

## 9. Example workflow (adding a new shape)

To add a new shape:

1. Create `MyShape.cpp`
2. Implement `hits()` + `boundingBox()`
3. Add plugin factory (`type()` + `create()`)
4. Add CMake target:

   ```
   raytracer_shape_myshape
   ```
5. Build project
6. Add GUI icon:

   ```
   plugins/raytracer_shape_myshape.png
   ```
7. Launch engine → shape appears automatically

---

## 10. Summary

A valid plugin =

* Shared library compiled via CMake
* Implements `IShape`
* Exposes `type()` + `create()`
* Proper intersection logic (`hits`)
* Optional bounding box (mandatory for finite shapes)
* Matching GUI image in `plugins/`

---

If you want, I can also:

* standardise your plugin API (cleaner interface, less boilerplate)
* or refactor this into a “plugin SDK” header to make adding shapes way faster
