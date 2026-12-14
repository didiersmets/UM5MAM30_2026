#include "mesh.h"
#include "adjacency.h"

VTAdjacency::VTAdjacency(const Mesh &m)
{
	size_t vtx_count = m.vertex_count();
	size_t tri_count = m.triangle_count();
	const TArray<uint32_t> &idx = m.indices;

	degree.resize(vtx_count);
	offset.resize(vtx_count);
	vtri.resize(3 * tri_count);

	for (size_t v = 0; v < vtx_count; v++) {
		degree[v] = 0;
	}
	for (size_t t = 0; t < tri_count; t++) {
		degree[idx[3 * t + 0]]++;
		degree[idx[3 * t + 1]]++;
		degree[idx[3 * t + 2]]++;
	}

	offset[0] = 0;
	for (size_t v = 1; v < vtx_count; v++) {
		offset[v] = offset[v - 1] + degree[v - 1];
	}

	TArray<uint32_t> cursor(vtx_count);
	for (size_t v = 0; v < vtx_count; v++) {
		cursor[v] = offset[v];
	}

	for (size_t t = 0; t < tri_count; t++) {
		uint32_t a = idx[3 * t + 0];
		uint32_t b = idx[3 * t + 1];
		uint32_t c = idx[3 * t + 2];
		vtri[cursor[a]].next = b;
		vtri[cursor[a]].prev = c;
		cursor[a]++;
		vtri[cursor[b]].next = c;
		vtri[cursor[b]].prev = a;
		cursor[b]++;
		vtri[cursor[c]].next = a;
		vtri[cursor[c]].prev = b;
		cursor[c]++;
	}
}
