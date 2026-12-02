#pragma once

#include "vec3.h"

/* Given a triangle ABC, computes the (symmetric) 3x3 mass M s.t.
 *
 *   M_{ij} := \int_{ABC} \phi_i \phi_j
 *
 * where \phi_0 := \phi_A, \phi_1 := \phi_B, \phi_2 := \phi_C
 * are the shape functions of the P1 Lagrange element associated
 * to ABC.
 *
 * Idea behind computation :
 * -------------------------
 *
 * Hiden for now.
 */
void inline mass(const Vec3d &AB, const Vec3d &AC, double *__restrict M)
{
    //计算三角形面积
    //Compute the area of the triangle
    double area = 0.5 * norm(cross(AB, AC));

    //计算对角元素
    //diagonal coefficient
    M[0] = area / 6.0;

    //计算非对角元素
    //off-diagonal coefficient
    M[1] = area / 12.0;
}