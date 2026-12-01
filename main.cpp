#include <iostream>
#include <cmath>
#include <algorithm>
#include <iomanip>  
#include "include/fem/stiffness.h"
#include "solutions/include/fem/stiffness.h"


using namespace std;

int main()
{
    Vec3d AB(1.0, 0.0, 0.0);
    Vec3d AC(0.0, 1.0, 0.0);

    double S1[6];
    double S2[6];

    version1::stiffness(AB, AC, S1);
    version2::stiffness(AB, AC, S2);

    auto printMatrix = [](const double* S)
    {
        cout << fixed << setprecision(10);

        cout << "[ " << setw(14) << S[0]
             << "  " << setw(14) << S[3]
             << "  " << setw(14) << S[4] << " ]\n";

        cout << "[ " << setw(14) << S[3]
             << "  " << setw(14) << S[1]
             << "  " << setw(14) << S[5] << " ]\n";

        cout << "[ " << setw(14) << S[4]
             << "  " << setw(14) << S[5]
             << "  " << setw(14) << S[2] << " ]\n";
    };

    cout << "\n===== VERSION 1 =====\n";
    printMatrix(S1);

    cout << "\n===== VERSION 2 =====\n";
    printMatrix(S2);

    double D[6];
    double maxError = 0.0;

    for (int i = 0; i < 6; i++)
    {
        D[i] = S1[i] - S2[i];
        maxError = max(maxError, abs(D[i]));
    }

    cout << "\n===== DIFFERENCE (V1 - V2) =====\n";
    printMatrix(D);


    if (maxError < 1e-10)
        cout << "Les deux matrices sont identiques ";
    else
        cout << "Les deux matrices presentent une difference.";

    return 0;
}
