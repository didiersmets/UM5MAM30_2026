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

void inline stiffness(const Vec3d &AB, const Vec3d &AC,double *__restrict S)
{
    //计算三角形面积
    //Compute the area of the triangle
    double area = 0.5 * norm(cross(AB, AC));

    //计算向量的内积
    //Compute the dot products
    double a = dot(AB, AB);
    double b = dot(AC, AC);
    double c = dot(AB, AC);

    //计算公共系数
    //Compute the common factor
    double factor = 1.0 / (4.0 * area);

    //计算对角元素
    //Diagonal coefficients
    S[0] = (a + b - 2.0 * c) * factor;
    S[1] = b * factor;
    S[2] = a * factor;

    //计算非对角元素
    //Off-diagonal coefficients
    S[3] = (c - b) * factor;
    S[4] = -c * factor;
    S[5] = (c - a) * factor;
}

