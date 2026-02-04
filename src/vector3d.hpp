#ifndef _LEDAS_VECTOR3D_H
#define _LEDAS_VECTOR3D_H

#include <limits>

namespace geom {

/**
 * @name Vector3D
 * 
 * @brief Class representing a 3D vector.
 */
class Vector3D {
private:
    float _x, _y, _z;

public:
    Vector3D(float x, float y, float z) noexcept : _x(x), _y(y), _z(z) {};
    ~Vector3D() noexcept { return; }

    /**
     * @name getX
     * @brief Gets vector's X coordinate.
     * @return Coordinate value.
     */
    float getX() const noexcept { return _x; }
    
    /**
     * @name getY
     * @brief Gets vector's Y coordinate.
     * @return Coordinate value.
     */
    float getY() const noexcept { return _y; }
    
    /**
     * @name getZ
     * 
     * @brief Gets vector's Z coordinate.
     * @return Coordinate value.
     */
    float getZ() const noexcept { return _z; }

    /**
     * @name isValid
     * 
     * @brief Checks whether vector is valid.
     * @return True if vector is valid, else - false.
     */
    bool isValid() const noexcept;

    /**
     * @name isCollinear
     * 
     * @brief Checks whether this vector is collinear to the specified vector.
     * @param other The target vector.
     * @param eps The maximum allowed difference for considering values equal.
     * @return True if vectors are collinear, else - false.
     */
    bool isCollinear(const Vector3D& other, const float eps=1e-9) const noexcept;

    /**
     * @name eq
     * 
     * @brief Compares two vectors for equality.
     * @param other Vector to compare.
     * @param eps The maximum allowed difference for considering values equal.
     * @return True if vectors are equal, else - false.
     */
    bool eq(const Vector3D& other, const float eps=1e-9) const noexcept;

    /**
     * @name add
     * 
     * @brief Adds this vector to the specified vector.
     * @param other Vector to add.
     * @return Result of operation.
     */
    Vector3D add(const Vector3D& other) const noexcept;

    /**
     * @name add
     * 
     * @brief Adds this vector to the specified vector.
     * @param other Vector to add.
     * @return Result of operation.
     */
    Vector3D substract(const Vector3D& other) const noexcept;

    /**
     * @name add
     * 
     * @brief Adds this vector to the specified vector.
     * @param other Vector to add.
     * @return Result of operation.
     */
    Vector3D scale(const float alpha) const noexcept;

    /**
     * @name distSqr
     * 
     * @brief Calculates the square of distance between this vector and specified vector.
     * @param other The target vector.
     * @return The square of the distance.
     */
    float distSqr(const Vector3D& other) const noexcept;

    /**
     * @name lengthSqr
     * 
     * @brief Calculates the square of the vector length.
     * @return The square of the length.
     */
    float lengthSqr() const noexcept;

    /**
     * @name cross
     * 
     * @brief Calculates the vector cross product.
     * @param other The target vector.
     * @return The cross product.
     */
    Vector3D cross(const Vector3D& other) const noexcept;

    friend Vector3D operator*(const Vector3D& v, const float alpha) noexcept {
        return v.scale(alpha);
    }

    friend Vector3D operator*(const float alpha, const Vector3D& v) noexcept {
        return v.scale(alpha);
    }

    Vector3D operator+(const Vector3D& other) const noexcept {
        return add(other);
    }

    Vector3D operator-(const Vector3D& other) const noexcept {
        return substract(other);
    }

    bool operator==(const Vector3D other) const noexcept {
        return eq(other);
    }
}; // class Vector3D

static const Vector3D ZERO_VECTOR3D(
    0.0f, 
    0.0f, 
    0.0f
);

static const Vector3D INVALID_VECTOR3D(
    std::numeric_limits<float>::quiet_NaN(),
    std::numeric_limits<float>::quiet_NaN(),
    std::numeric_limits<float>::quiet_NaN()
);
} // namespace geom

#endif // _LEDAS_VECTOR3D_H
