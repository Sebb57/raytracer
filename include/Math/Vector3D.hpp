/*
** EPITECH PROJECT, 2026
** BSRaytracer
** File description:
** Vector3D.hpp
*/

#pragma once
#ifndef VECTOR3D_HPP_
    #define VECTOR3D_HPP_

#include <exception>
#include <string>

namespace Math {

class Vector3D {
    public:
        double x = 0;
        double y = 0;
        double z = 0;

        Vector3D() = default;
        Vector3D(double x, double y, double z);
        ~Vector3D() = default;

        Vector3D operator+(const Vector3D other) const;
        Vector3D& operator+=(const Vector3D other) noexcept;
        Vector3D operator-(const Vector3D other) const;
        Vector3D& operator-=(const Vector3D other) noexcept;
        Vector3D operator*(const Vector3D other) const;
        Vector3D operator*(double value) const;
        Vector3D& operator*=(const Vector3D other) noexcept;
        Vector3D& operator*=(double value) noexcept;
        Vector3D operator/(const Vector3D other) const;
        Vector3D operator/(double value) const;
        Vector3D& operator/=(const Vector3D other);
        Vector3D& operator/=(double value);

        double length() const noexcept;
        double dot(const Vector3D other) const noexcept;
        Vector3D normalize() const;
        static Vector3D cross(const Vector3D& a, const Vector3D& b) noexcept;
        Vector3D rotateX(double angle);
        Vector3D rotateY(double angle);
        Vector3D rotateZ(double angle);
        Vector3D rotate(const Vector3D& rotation);
};

class MathException : public std::exception {
    protected:
        std::string _msg;
    public:
        MathException(std::string msg) : _msg(msg) {}

        virtual const char* what() const noexcept { return this->_msg.c_str(); }
};

class DivisionByZeroException : public MathException {
    public:
        DivisionByZeroException() : MathException("Division by zero") {}
};

}

#endif /* VECTOR3D_HPP_ */
