#include <iostream>
#include <iomanip>

#include "src/vector3d.hpp"
#include "src/segment3d.hpp"

int main() {
    using geom::Vector3D;
    using geom::Segment3D;

    // Segment 1: from (0,0,0) to (1,0,0)
    Vector3D a_start(0.0f, 0.0f, 0.0f);
    Vector3D a_end(1.0f, 0.0f, 0.0f);
    Segment3D segA(a_start, a_end);

    // Segment 2: vertical through x=0.5 on the same plane z=0
    Vector3D b_start(0.5f, -1.0f, 0.0f);
    Vector3D b_end(0.5f,  1.0f, 0.0f);
    Segment3D segB(b_start, b_end);

    Vector3D inter = segA.intersect(segB);

    if (!inter.isValid()) {
        std::cout << "No intersection or parallel/invalid segments\n";
        return 0;
    }

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Intersection: ("
              << inter.getX() << ", "
              << inter.getY() << ", "
              << inter.getZ() << ")\n";

    return 0;
}
