#include "mesh.h"
#include "adjacency.h"

VTAdjacency::VTAdjacency(const Mesh &m)
{
	int n_ver = m.vertex_count();
	int n_tri = m.triangle_count();

	/* Compute degree of each vertice */
	degree.resize(n_ver);
	for (int t = 0; t < n_tri; t++) {
		for (int i = 0; i < 3; i++) {
			degree[m.indices[3*t + i]] += 1;
		}
	}

	/* Find neighboors (with copy) of each vertice
	neighboor[i] is a neigboor of v if
	degree[0] + ... + degree[v-1] <= i < degree[0] + ... + degree[v] */
	vtri.resize(3 * n_tri);

	offset.resize(n_ver);  /* offset[i] = starting position in vtri of neighboors of vertice i */
	offset[0] = 0;
	for (int v = 1; v < n_ver; v++) {
		offset[v] = offset[v - 1] + degree[v - 1];
	}

	for (int t = 0; t < n_tri; t++) {
		uint32_t v0 = m.indices[3*t];
		uint32_t v1 = m.indices[3*t + 1];
		uint32_t v2 = m.indices[3*t + 2];

		vtri[offset[v0]] = {v1, v2};
		vtri[offset[v1]] = {v0, v2};
		vtri[offset[v2]] = {v0, v1};

		offset[v0] += 1;
		offset[v1] += 1;
		offset[v2] += 1;
	}

	/* Reinit offset */
	for (int v = 0; v < n_ver; v++) {
		offset[v] -= degree[v];
	}
}
