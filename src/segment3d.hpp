#ifndef _LEDAS_SEGMENT_H
#define _LEDAS_SEGMENT_H

#include "vector3d.hpp"

namespace geom

{
/**
 * @name Segment3D
 * 
 * @brief Class representing a 3D line segment.
 */
class Segment3D
{
private:
    Vector3D _start, _end;
public:
    Segment3D(const Vector3D& start, const Vector3D& end) : 
        _start(start), 
        _end(end) 
    {};

    ~Segment3D() {
        return;
    }

    /**
     * @name containsPoint
     * 
     * @brief Checks whether the segment contains the specified point.
     * @param point The target point.
     * @param eps The tolerance for floating-point comparisons.
     * @return True if the point lies on the segment, else - false.
     */
    bool containsPoint(const Vector3D& point, const float eps=1e-9) const noexcept;

    /**
     * @name intersect
     * 
     * @brief Finds the intersection point of this line segment and specified line segment.
     * @param other The target 3D line segment.
     * @return The intersection point
     * 
     * @throws
     */
    Vector3D intersect(const Segment3D& other, const float eps=1e-9) const;

private:

    /**
     * @name intersectCollinearSegments
     * 
     * @brief Finds the intersection point of two collinear segments.
     * @param other The target 3D line segment.
     * @param eps The tolerance for floating-point comparisons.
     * @return The intersection point
     */
    Vector3D intersectCollinearSegments(
        const Segment3D& other,
        const double eps = 1e-9
    ) const;
}; // class Segment3d

} // namespace geom
#endif // _LEDAS_SEGMENT_H
