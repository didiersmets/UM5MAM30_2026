#include "mesh.h"
#include "adjacency.h"

VTAdjacency::VTAdjacency(const Mesh &m)
{

	/* Your implementation goes here */
	degree.resize(m.vertex_count());
	offset.resize(m.vertex_count());
	for (int i = 0; i < m.vertex_count(); i++) {
		degree[i] = 0;
		offset[i] = 0;
	}
	vtri.resize(3 * m.triangle_count());
	for (int k=0; m.triangle_count();k++){
		degree[m.indices[3*k]]+=1;
		degree[m.indices[3*k+1]]+=1;
		degree[m.indices[3*k+2]]+=1;
	}
	for (int k=1; m.vertex_count();k++){
		offset[k]=offset[k-1]+degree[k-1];
	}
	for (int tri=0; tri < m.triangle_count();tri++){
		uint32_t a = m.indices[3 * tri + 0];
		uint32_t b = m.indices[3 * tri + 1];
		uint32_t c = m.indices[3 * tri + 2];

		vtri[a].next=b;
		vtri[a].prev=c;
		vtri[b].next=c;
		vtri[b].prev=a;
		vtri[c].next=a;
		vtri[c].prev=b;


	}
}
