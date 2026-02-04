#include "segment3d.hpp"
#include "util/mathUtil.hpp"

#include <algorithm>

bool geom::Segment3D::containsPoint(const geom::Vector3D& point, const float eps) const noexcept {
    Vector3D AP = point - _start;
    Vector3D AB = _end - _start;
    
    const float abLen2 = AB.lengthSqr();
    if (abLen2 < eps * eps) {
        return AP.lengthSqr() <= eps * eps;
    }

    Vector3D crossProd = AP.cross(AB);
    if (crossProd.lengthSqr() > eps * eps) {
        return false;
    }
    double t = (AP.getX() * AB.getX() + AP.getY() * AB.getY() + AP.getZ() * AB.getZ()) / abLen2;

    return (-eps <= t) && (t <= 1.0 + eps);
}

geom::Vector3D geom::Segment3D::intersect(const geom::Segment3D& other, const float eps) const {
    Vector3D u = _end - _start, v = other._end - other._start; 
    
    if (u.lengthSqr() < eps * eps) {
        if (other.containsPoint(_start)) {
            return _start;
        }
        return geom::INVALID_VECTOR3D;
    }
    
    if (v.lengthSqr() < eps * eps) {
        if (containsPoint(other._start)) {
            return other._start;
        }
        return geom::INVALID_VECTOR3D;
    }

    Vector3D w = other._start - _start, crossUV = u.cross(v);
    
    if (crossUV.lengthSqr() < eps * eps) {
        if (w.isCollinear(u, eps) == false) {
            return geom::INVALID_VECTOR3D;
        }
        return intersectCollinearSegments(other, eps);
    }
     
    std::vector<double> solution;

    double detXY = geom::MathUtil::det(
        2,
        {
            u.getX(), -v.getX(),
            u.getY(), -v.getY()
        },
        eps
    );

    double detXZ = geom::MathUtil::det(
        2,
        {
            u.getX(), -v.getX(),
            u.getZ(), -v.getZ()
        },
        eps
    );
    
    double detYZ = geom::MathUtil::det(
        2,
        {
            u.getY(), -v.getY(),
            u.getZ(), -v.getZ()
        },
        eps
    );

    std::vector<double> A, C;
    
    if (std::abs(detXY) >= std::abs(detXZ) && std::abs(detXY) >= std::abs(detYZ)) {
        A = {
            u.getX(), -v.getX(),
            u.getY(), -v.getY()
        };
        C = {w.getX(), w.getY()};
    } else if (std::abs(detXZ) >= std::abs(detYZ)) {
        A = {
            u.getX(), -v.getX(),
            u.getZ(), -v.getZ()
        };
        C = {w.getX(), w.getZ()};
    } else {
        A = {
            u.getY(), -v.getY(),
            u.getZ(), -v.getZ()
        };
        C = {w.getY(), w.getZ()};
    }

    solution = geom::MathUtil::solveLinearSystem(C.size(), A, C, eps);
    
    if (solution.size() != C.size()) {
        return geom::INVALID_VECTOR3D;
    }
    
    double t = solution[0], s = solution[1];
    
    if (t < -eps || t > 1.0 + eps || s < -eps || s > 1.0 + eps) {
        return geom::INVALID_VECTOR3D;
    }
    
    Vector3D P1 = _start + u * t, P2 = other._start + v * s;
    
    if (P1.distSqr(P2) > eps * eps) {
        return geom::INVALID_VECTOR3D;
    }
    
    /*
    // Убедимся, что точка точно лежит на обоих отрезках
    if (!isPointOnSegment(P1, A, B, eps) || !isPointOnSegment(P1, C, D, eps)) {
        return std::nullopt; // На всякий случай
    }
    */
    
    return P1;
}

geom::Vector3D geom::Segment3D::intersectCollinearSegments(
    const geom::Segment3D& other,
    const double eps
) const {
    const Vector3D& A = _start, B = _end, C = other._start, D = other._end;
    Vector3D AB = B - A;
    double ab2 = AB.lengthSqr();

    double t0 = ((C - A).getX() * AB.getX() + (C - A).getY() * AB.getY() + (C - A).getZ() * AB.getZ()) / ab2;
    double t1 = ((D - A).getX() * AB.getX() + (D - A).getY() * AB.getY() + (D - A).getZ() * AB.getZ()) / ab2;

    if (t0 > t1) {
        std::swap(t0, t1);
    }

    if (t0 > 1.0 + eps || t1 < -eps) {
        return geom::INVALID_VECTOR3D;
    }

    double tIntersect = std::max(0.0, t0);
    tIntersect = std::min(1.0, tIntersect);

    return A + AB * static_cast<float>(tIntersect);
}