#include "mesh.h"
#include "adjacency.h"

VTAdjacency::VTAdjacency(const Mesh& m)
{
    // Degree of each vertex
    int N = m.triangle_count();

    for (int i = 0; i < N; i++) {
        int* t = m.indices[i];
        for (int j = 0; j < 3; j++) {
            VTAdjacency.degree[t[j]]++;
        }
    }

    // Offset -> cumulative sum
    int sum = 0;
    for (int i = 0; i < N; i++) {
        VTAdjacency.offset[i] = sum;
        sum += VTAdjacency.degree[i];
    }

    // Fill vertex-triangle adjacency
    for (int i = 0; i < N; i++) {
        int* t = m.indices[i];
        for (int j = 0; j < 3; j++) {
            int jprev = (j-1) % 3;
            int jnext = (j + 1) % 3;

            int tj = t[j];
            int pos = VTAdjacency.offset[tj];

            // next available position
            while (pos < VTAdjacency.offset[tj] + VTAdjacency.degree[tj]
                && VTAdjacency.vtri[pos].filled() { // added a .filled() method for conveniance here
                pos++;
            }

            VTAdjacency.vtri[pos].prev = t[jprev];
            VTAdjacency.vtri[pos].next = t[jnext];
        }
    }
}