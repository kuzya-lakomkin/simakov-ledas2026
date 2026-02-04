#ifndef _LEDAS_MATH_ULTIL_H
#define _LEDAS_MATH_ULTIL_H

#include <cstdint>
#include <vector>

namespace geom {

class MathUtil
{
public:
    /**
     * @name solveLinearSystem
     * 
     * @brief Solves a system of linear equations Ax = b using Gaussian elimination.
     * @param n The number of equations (and variables).
     * @param A The coefficient matrix (n x n).
     * @param b The right-hand side vector (n).
     * @param eps The tolerance for detecting singularity.
     * @return The solution vector x (n) if the system has a unique solution, else an empty vector.
     */
    static std::vector<double> solveLinearSystem(
        const uint32_t n,
        const std::vector<double>& A,
        const std::vector<double>& b,
        double eps = 1e-9
    ) noexcept;

    /**
     * @name det
     * 
     * @brief Calculates the determinant of a square matrix.
     * @param n The size of the matrix (n x n).
     * @param matrix The matrix represented as a flat vector (row-major order).
     * @param eps The tolerance for numerical stability.
     * @return The determinant value.
     */
    static double det(
        const uint32_t n,
        const std::vector<float>& matrix,
        const double eps = 1e-9
    ) noexcept;
}; // class MathUtil
} // namespace geom
#endif // _LEDAS_MATH_ULTIL_H
