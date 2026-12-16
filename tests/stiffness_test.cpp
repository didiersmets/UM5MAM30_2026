
#include <iostream>
#include <cassert>
#include <cmath>

#include "stiffness.h"

int main()
{
    Vec3d AB(1.0, 0.0, 0.0);
    Vec3d AC(0.0, 1.0, 0.0);

    double S[6];

    stiffness(AB, AC, S);

    // Expected values
    double expected[6] = {
        1.0,    // S00
        0.5,    // S11
        0.5,    // S22
       -0.5,    // S01
        0.0,    // S12
       -0.5     // S20
    };

    for (int i = 0; i < 6; i++)
    {
        assert(std::abs(S[i] - expected[i]) < 1e-12);
    }

    std::cout << "Stiffness test passed!" << std::endl;

    for (int i = 0; i < 6; i++)
    {
        std::cout << "S[" << i << "] = " << S[i] << std::endl;
    }

    return 0;
}
