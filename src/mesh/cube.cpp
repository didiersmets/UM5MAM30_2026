#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "cube.h"
#include "math_utils.h"
#include "mesh.h"
#include "sys_utils.h"
#include "vec3.h"

static void load_cube_vertices(Vec3 *pos, size_t subdiv);
static void load_cube_indices(uint32_t *idx, size_t subdiv);

int load_cube(Mesh &m, size_t subdiv)
{
	/* Check subdiv is reasonable and return error if not */
	if (subdiv <= 0 || subdiv > (1 << 14) /* 16K */) {
		return (-1);
	}

	size_t n = subdiv + 1;

	/* Reserve memory for vertices and indices */
	m.positions.resize(6 * POW2(n));
	m.indices.resize(36 * POW2(subdiv));

	load_cube_vertices(m.positions.data, subdiv);

	/* Build corresponding triangulation indices */
	load_cube_indices(m.indices.data, subdiv);

	return (0);
}

static void load_cube_vertices(Vec3 *pos, size_t subdiv)
{
	size_t ni = subdiv - 1;
	size_t index = 0;
	float f = (float)1 / subdiv;

	// Face devant  (y = -1)
	for (size_t i = 1; i < subdiv; i++) {
		for (size_t j = 1; j < subdiv; j++) {
			pos[index++] = Vec3(-1.0 + 2.0 * i * f, -1.0,
					    -1.0 + 2.0 * j * f);
		}
	}
	// Face droite  (x = +1)
	for (size_t i = 1; i < subdiv; i++) {
		for (size_t j = 1; j < subdiv; j++) {
			pos[index++] = Vec3(1.0, -1.0 + 2.0 * i * f,
					    -1.0 + 2.0 * j * f);
		}
	}
	// Face derrière (y = +1)
	for (size_t i = 1; i < subdiv; i++) {
		for (size_t j = 1; j < subdiv; j++) {
			pos[index++] = Vec3(1.0 - 2.0 * i * f, 1.0,
					    -1.0 + 2.0 * j * f);
		}
	}
	// Face gauche   (x = -1)
	for (size_t i = 1; i < subdiv; i++) {
		for (size_t j = 1; j < subdiv; j++) {
			pos[index++] = Vec3(-1.0, -1.0 + 2.0 * i * f,
					    -1.0 + 2.0 * j * f);
		}
	}
	// Face haut     (z = +1)
	for (size_t i = 1; i < subdiv; i++) {
		for (size_t j = 1; j < subdiv; j++) {
			pos[index++] = Vec3(-1.0 + 2.0 * i * f,
					    -1.0 + 2.0 * j * f, 1.0);
		}
	}
	// Face bas      (z = -1)
	for (size_t i = 1; i < subdiv; i++) {
		for (size_t j = 1; j < subdiv; j++) {
			pos[index++] = Vec3(-1.0 + 2.0 * i * f,
					    -1.0 + 2.0 * j * f, -1.0);
		}
	}

	// Bords
	for (size_t k = 1; k < subdiv; k++) {
		float t = -1.0 + 2.0 * k * f;
		pos[index++] = Vec3(t, -1.0, -1.0);
		pos[index++] = Vec3(1.0, t, -1.0);
		pos[index++] = Vec3(-t, 1.0, -1.0);
		pos[index++] = Vec3(-1.0, -t, -1.0);
	}
	for (size_t k = 1; k < subdiv; k++) {
		float t = -1.0 + 2.0 * k * f;
		pos[index++] = Vec3(t, -1.0, 1.0);
		pos[index++] = Vec3(1.0, t, 1.0);
		pos[index++] = Vec3(-t, 1.0, 1.0);
		pos[index++] = Vec3(-1.0, -t, 1.0);
	}
	for (size_t k = 1; k < subdiv; k++) {
		float t = -1.0 + 2.0 * k * f;
		pos[index++] = Vec3(-1.0, -1.0, t);
		pos[index++] = Vec3(1.0, -1.0, t);
		pos[index++] = Vec3(1.0, 1.0, t);
		pos[index++] = Vec3(-1.0, 1.0, t);
	}

	// Les coins
	pos[index++] = Vec3(-1.0, -1.0, -1.0);
	pos[index++] = Vec3(-1.0, 1.0, -1.0);
	pos[index++] = Vec3(1.0, 1.0, -1.0);
	pos[index++] = Vec3(1.0, -1.0, -1.0);
	pos[index++] = Vec3(-1.0, -1.0, 1.0);
	pos[index++] = Vec3(-1.0, 1.0, 1.0);
	pos[index++] = Vec3(1.0, 1.0, 1.0);
	pos[index++] = Vec3(1.0, -1.0, 1.0);

	assert(index == 6 * ni * ni + 12 * ni + 8);
}

// Donne l'index d'un point
static uint32_t cube_vertex_index(int x, int y, int z, int subdiv)
{
	int ni = subdiv - 1;
	uint32_t face_base = 6 * (uint32_t)(ni * ni);
	uint32_t edge_base = face_base + (uint32_t)(12 * ni);
	int cx = (x == 0) ? -1 : ((x == subdiv) ? 1 : 0);
	int cy = (y == 0) ? -1 : ((y == subdiv) ? 1 : 0);
	int cz = (z == 0) ? -1 : ((z == subdiv) ? 1 : 0);
	int fixed = (cx != 0) + (cy != 0) + (cz != 0);

	// Coin
	if (fixed == 3) {
		uint32_t c;
		if (z == 0)
			c = (cy < 0) ? ((cx < 0) ? 0 : 3) : ((cx < 0) ? 1 : 2);
		else
			c = (cy < 0) ? ((cx < 0) ? 4 : 7) : ((cx < 0) ? 5 : 6);
		return edge_base + c;
	}
	// Bords
	if (fixed == 2) {
		if (cz != 0) {
			uint32_t block = (cz > 0) ? 4u * (uint32_t)ni : 0u;
			int k, slot;
			if (cy < 0) { // y=0 edge: (k,0,z)
				k = x;
				slot = 0;
			} else if (cy > 0) { // y=1 edge: (1-k,1,z)
				k = subdiv - x;
				slot = 2;
			} else if (cx > 0) { // x=1 edge: (1,k,z)
				k = y;
				slot = 1;
			} else { // x=0 edge: (0,1-k,z)
				k = subdiv - y;
				slot = 3;
			}
			return face_base + block +
			       (uint32_t)(4 * (k - 1) + slot);
		}
		int slot = (cy < 0) ? (cx > 0 ? 1 : 0) : (cx > 0 ? 2 : 3);
		return face_base + 8 * (uint32_t)ni +
		       (uint32_t)(4 * (z - 1) + slot);
	}

	if (cx != 0) {
		uint32_t f = (cx > 0) ? 1 : 3;
		return f * (uint32_t)(ni * ni) +
		       (uint32_t)((y - 1) * ni + (z - 1));
	}
	if (cy != 0) {
		uint32_t f = (cy > 0) ? 2 : 0;
		int a = (f == 2) ? (subdiv - x - 1) : (x - 1);
		return f * (uint32_t)(ni * ni) + (uint32_t)(a * ni + (z - 1));
	}
	uint32_t f = (cz > 0) ? 4 : 5;
	return f * (uint32_t)(ni * ni) + (uint32_t)((x - 1) * ni + (y - 1));
}

static void load_cube_indices(uint32_t *idx, size_t subdiv)
{
	size_t index = 0;
	int n = (int)subdiv;

	for (int fi = 0; fi < 6; fi++) {
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++) {
				int x[4], y[4], z[4];
				switch (fi) {
				case 0:
					x[0] = i, y[0] = 0, z[0] = j;
					x[1] = i + 1, y[1] = 0, z[1] = j;
					x[2] = i + 1, y[2] = 0, z[2] = j + 1;
					x[3] = i, y[3] = 0, z[3] = j + 1;
					break;
				case 1:
					x[0] = n, y[0] = i, z[0] = j;
					x[1] = n, y[1] = i + 1, z[1] = j;
					x[2] = n, y[2] = i + 1, z[2] = j + 1;
					x[3] = n, y[3] = i, z[3] = j + 1;
					break;
				case 2:
					x[0] = i, y[0] = n, z[0] = j;
					x[1] = i, y[1] = n, z[1] = j + 1;
					x[2] = i + 1, y[2] = n, z[2] = j + 1;
					x[3] = i + 1, y[3] = n, z[3] = j;
					break;
				case 3:
					x[0] = 0, y[0] = i, z[0] = j;
					x[1] = 0, y[1] = i, z[1] = j + 1;
					x[2] = 0, y[2] = i + 1, z[2] = j + 1;
					x[3] = 0, y[3] = i + 1, z[3] = j;
					break;
				case 4:
					x[0] = i, y[0] = j, z[0] = n;
					x[1] = i + 1, y[1] = j, z[1] = n;
					x[2] = i + 1, y[2] = j + 1, z[2] = n;
					x[3] = i, y[3] = j + 1, z[3] = n;
					break;
				default:
					x[0] = i, y[0] = n - j, z[0] = 0;
					x[1] = i + 1, y[1] = n - j, z[1] = 0;
					x[2] = i + 1, y[2] = n - j - 1,
					z[2] = 0;
					x[3] = i, y[3] = n - j - 1, z[3] = 0;
					break;
				}
				uint32_t a =
					cube_vertex_index(x[0], y[0], z[0], n);
				uint32_t b =
					cube_vertex_index(x[1], y[1], z[1], n);
				uint32_t c =
					cube_vertex_index(x[2], y[2], z[2], n);
				uint32_t d =
					cube_vertex_index(x[3], y[3], z[3], n);
				idx[index++] = a;
				idx[index++] = b;
				idx[index++] = c;
				idx[index++] = a;
				idx[index++] = c;
				idx[index++] = d;
			}
		}
	}
	assert(index == 36 * POW2(subdiv));
}
