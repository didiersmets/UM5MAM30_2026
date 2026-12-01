#pragma once

#include "vec3.h"

/* Given a triangle ABC, computes the (symmetric) 3x3 stiffness matrix S s.t.
 *
 *   S_{ij} := \int_{ABC} \nabla \phi_i \cdot \nabla \phi_j
 *
 * where \phi_0 := \phi_A, \phi_1 := \phi_B, \phi_2 := \phi_C
 * are the shape functions of the P1 Lagrange element associated
 * to ABC.
 *
 * Input : the vectors AB and AC.
 * Output: the six coefficients S_{00} S_{11} S_{22} S_{01} S_{12} S_{20},
 *         corresponding to the interactions A<->A, B<->B, C<->C, A<->B, B<->C,
 *         C<->A
 *
 * Idea behind computation :
 * -------------------------
 *
 * Hiden for now.
 *
 */

namespace version2 {
    void inline stiffness(const Vec3d &AB, const Vec3d &AC,
                          double *__restrict S)
    {
        // S is shaped like :
        // [ S_0 S_3 S_4 ]
        // [ S_3 S_1 S_5 ]
        // [ S_4 S_5 S_2 ]

        Vec3d BC = AC - AB;

        double A = 2.0 * norm(cross(-AC, AB));

        S[0] = norm2(BC) / A;
        S[1] = norm2(AC) / A;
        S[2] = norm2(AB) / A;
        S[3] = dot(AC, -BC) / A;
        S[4] = dot(-AC, AB) / A;
        S[5] = dot(AB, BC) / A;
    }

}
