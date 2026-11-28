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
void inline stiffness(const Vec3d &AB, const Vec3d &AC, double *__restrict S)
{
	Vec3d w = cross(AB, AC);

	double area = 0.5 * norm(w);
	double inv_4_area = 1.0 / (4.0 * area);

	Vec3d CB = AB - AC;

	double ab2 = norm2(AB);
	double ac2 = norm2(AC);
	double cb2 = norm2(CB);

	*S = cb2 * inv_4_area;
	*(S + 1) = ac2 * inv_4_area;
	*(S + 2) = ab2 * inv_4_area;

	*(S + 3) = dot(AC, CB) * inv_4_area;
	*(S + 4) = dot(AC, -AB) * inv_4_area;
	*(S + 5) = dot(-AB, CB) * inv_4_area;
}
