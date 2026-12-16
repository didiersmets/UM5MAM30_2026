#include "mesh.h"
#include "adjacency.h"


VTAdjacency::VTAdjacency(const Mesh &m)
    : degree(m.vertex_count(), 0), offset(m.vertex_count()), vtri(3 * m.triangle_count())
{
	size_t nv = m.vertex_count();
	size_t nt = m.triangle_count();

	// Calcul des degres : chaque sommet d'un triangle gagne +1 triangle incident.
	for (size_t t = 0; t < nt; ++t) {
		for (int k = 0; k < 3; ++k) {
			++degree[m.indices[3 * t + k]];
		}
	}

	//    offset[i] = degree[0] + ... + degree[i-1].
	uint32_t acc = 0;
	for (size_t i = 0; i < nv; ++i) {
		offset[i] = acc;
		acc += degree[i];
	}

	// Remplissage de vtri. fill[a] compte combien de triangles ont deja
	//    ete ranges dans la zone de a, ce qui donne la prochaine case libre.
	TArray<uint32_t> fill(nv, 0);
	for (size_t t = 0; t < nt; ++t) {
		for (int k = 0; k < 3; ++k) {
			// Sommet courant a, et les deux autres sommets dans l'ordre
			// du triangle : b le suivant, c le precedent.
			uint32_t a = m.indices[3 * t + k];
			uint32_t b = m.indices[3 * t + (k + 1) % 3];
			uint32_t c = m.indices[3 * t + (k + 2) % 3];
			VTri &vt = vtri[offset[a] + fill[a]];
			vt.next = b; vt.prev = c;
			++fill[a];
		}
	}
}
