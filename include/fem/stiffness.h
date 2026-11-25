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
	const Vec3d AhA = - AB + dot(AB, BC) / pow(norm(BC), 2) * BC;
	const Vec3d BhB = - BC - dot(BC, AC) / pow(norm(AC), 2) * AC;
	const Vec3d ChC = AC - dot(AC, AB) / pow(norm(AB), 2) * AB;
	double area = norm(cross(AB, AC));
	S[0] = area / pow(norm(AhA), 2);
	S[1] = area / pow(norm(BhB), 2);
	S[2] = area / pow(norm(ChC), 2);
	S[3] = area * dot(AhA, BhB) / pow(norm(AhA), 2) / pow(norm(BhB), 2);
	S[4] = area * dot(BhB, ChC) / pow(norm(BhB), 2) / pow(norm(ChC), 2);
	S[5] = area * dot(ChC, AhA) / pow(norm(ChC), 2) / pow(norm(AhA), 2);
}
