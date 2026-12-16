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
	const Vec3d BC = AC - AB;
	const Vec3d AhA = - AB + dot(AB, BC) / norm2(BC) * BC;
	const Vec3d BhB = - BC - dot(BC, AC) / norm2(AC) * AC;
	const Vec3d ChC = AC - dot(AC, AB) / norm2(AB) * AB;
	double area = norm(cross(AB, AC));
	S[0] = area / norm2(AhA);
	S[1] = area / norm2(BhB);
	S[2] = area / norm2(ChC);
	S[3] = area * dot(AhA, BhB) / norm2(AhA) / norm2(BhB);
	S[4] = area * dot(BhB, ChC) / norm2(BhB) / norm2(ChC);
	S[5] = area * dot(ChC, AhA) / norm2(ChC) / norm2(AhA);
}
