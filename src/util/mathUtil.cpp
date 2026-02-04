#include "mathUtil.hpp"

#include <cmath>
#include <algorithm>
#include <vector>

double geom::MathUtil::det(
    const uint32_t n,
    const std::vector<float>& matrix,
    const double eps) noexcept
{
    if (n == 0) return 1.0;
    if (matrix.size() != static_cast<size_t>(n) * n) return NAN;

    std::vector<double> mat(n * n);
    for (size_t i = 0; i < matrix.size(); ++i) {
        mat[i] = static_cast<double>(matrix[i]);
    }

    double determinant = 1.0;

    for (uint32_t i = 0; i < n; ++i) {
        uint32_t pivot_row = i;
        double max_val = std::fabs(mat[i * n + i]);
        for (uint32_t r = i + 1; r < n; ++r) {
            double v = std::fabs(mat[r * n + i]);
            if (v > max_val) {
                max_val = v;
                pivot_row = r;
            }
        }

        if (max_val < eps) return 0.0;

        if (pivot_row != i) {
            for (uint32_t c = i; c < n; ++c) {
                std::swap(mat[i * n + c], mat[pivot_row * n + c]);
            }
            determinant = -determinant;
        }

        determinant *= mat[i * n + i];

        double pivot = mat[i * n + i];
        for (uint32_t r = i + 1; r < n; ++r) {
            double factor = mat[r * n + i] / pivot;
            for (uint32_t c = i; c < n; ++c) {
                mat[r * n + c] -= factor * mat[i * n + c];
            }
        }
    }

    return determinant;
}

std::vector<double> geom::MathUtil::solveLinearSystem(
	const uint32_t n,
	const std::vector<double>& A,
	const std::vector<double>& b,
	double eps) noexcept
{
	if (n == 0) return {};
	if (A.size() != static_cast<size_t>(n) * n) return {};
	if (b.size() != n) return {};

	std::vector<double> mat = A;
	std::vector<double> rhs = b;
	std::vector<double> x(n, 0.0);

	for (uint32_t i = 0; i < n; ++i) {
		uint32_t pivot_row = i;
		double max_val = std::fabs(mat[i * n + i]);
		for (uint32_t r = i + 1; r < n; ++r) {
			double v = std::fabs(mat[r * n + i]);
			if (v > max_val) {
				max_val = v;
				pivot_row = r;
			}
		}

		if (max_val < eps) return {};

		if (pivot_row != i) {
			for (uint32_t c = i; c < n; ++c) {
				std::swap(mat[i * n + c], mat[pivot_row * n + c]);
			}
			std::swap(rhs[i], rhs[pivot_row]);
		}

		double pivot = mat[i * n + i];
		for (uint32_t r = i + 1; r < n; ++r) {
			double factor = mat[r * n + i] / pivot;
			for (uint32_t c = i; c < n; ++c) {
				mat[r * n + c] -= factor * mat[i * n + c];
			}
			rhs[r] -= factor * rhs[i];
		}
	}

	for (int i = static_cast<int>(n) - 1; i >= 0; --i) {
		double sum = rhs[i];
		for (uint32_t j = i + 1; j < n; ++j) {
			sum -= mat[i * n + j] * x[j];
		}
		double diag = mat[i * n + i];
		if (std::fabs(diag) < eps) return {};
		x[i] = sum / diag;
	}

	return x;
}