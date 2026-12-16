
#include <iostream>
#include <cassert>
#include <cmath>

#include "mass.h"

int main()
{
    // Triangle:
    // A = (0,0,0)
    // B = (1,0,0)
    // C = (0,1,0)

    Vec3d AB(1.0, 0.0, 0.0);
    Vec3d AC(0.0, 1.0, 0.0);

    double M[2];

    mass(AB, AC, M);

    // Area = 0.5
    // M[0] = Area / 6 = 1/12
    // M[1] = Area / 12 = 1/24

    assert(std::abs(M[0] - 1.0 / 12.0) < 1e-12);
    assert(std::abs(M[1] - 1.0 / 24.0) < 1e-12);

    std::cout << "Mass test passed!" << std::endl;
    std::cout << "M[0] = " << M[0] << std::endl;
    std::cout << "M[1] = " << M[1] << std::endl;

    return 0;
}
