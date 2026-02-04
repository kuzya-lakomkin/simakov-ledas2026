#include "vector3d.hpp"

#include <math.h>

bool geom::Vector3D::eq(const geom::Vector3D& other, const float eps) const noexcept {
    return (fabs(_x - other._x) <= eps) && 
           (fabs(_y - other._y) <= eps) && 
           (fabs(_z - other._z) <= eps);
}

bool geom::Vector3D::isValid() const noexcept {
    return !(
        isnan(_x) || isnan(_y) || isnan(_z)
    );
}

bool geom::Vector3D::isCollinear(const geom::Vector3D& other, const float eps) const noexcept {
    geom::Vector3D crossProd = cross(other);
    return crossProd.lengthSqr() <= eps * eps;
}

geom::Vector3D geom::Vector3D::add(const geom::Vector3D& other) const noexcept {
    return geom::Vector3D(_x + other._x, _y + other._y, _z + other._z);
}

geom::Vector3D geom::Vector3D::substract(const geom::Vector3D& other) const noexcept {
    return geom::Vector3D(_x - other._x, _y - other._y, _z - other._z);
}

geom::Vector3D geom::Vector3D::scale(const float alpha) const noexcept {
    return geom::Vector3D(_x * alpha, _y * alpha, _z * alpha);
}

float geom::Vector3D::distSqr(const geom::Vector3D& other) const noexcept {
    const float dx = other._x - _x, dy = other._y - _y, dz = other._z - _z;
    return dx * dx + dy * dy + dz * dz;
}

float geom::Vector3D::lengthSqr() const noexcept {
    return _x * _x + _y * _y + _z * _z;
}

geom::Vector3D geom::Vector3D::cross(const geom::Vector3D& other) const noexcept {
    const float x = (_y * other._z - _z * other._y), 
                y = (_z * other._x - _x * other._z), 
                z = (_x * other._y - _y * other._x);

    return Vector3D(x, y, z);
}
