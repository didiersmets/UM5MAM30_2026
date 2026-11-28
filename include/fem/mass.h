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
// M is an array with 2 elements, the first one is the diagonal part of the matrix,
// the second one is the off_diag part of the matrix
void inline mass(const Vec3d &AB, const Vec3d &AC, double *__restrict M)
{
	Vec3d w = cross(AB, AC);

	double area = 0.5 * norm(w);

	*M = (1.0 / 6) * area;
	*(M + 1) = (1.0 / 12) * area;
}
