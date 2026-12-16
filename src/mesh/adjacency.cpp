#include "mesh.h"
#include "adjacency.h"

VTAdjacency::VTAdjacency(const Mesh &m)
{
	//here my implementation:
	size_t nb_vertices = m.vertex_count();
	size_t nb_triangles = m.triangle_count();
	TArray<uint32_t> degrees(nb_vertices, 0);
	TArray<uint32_t> offset(nb_vertices, 0);
	TArray<uint32_t> degree_counter(nb_vertices, 0);
	TArray<VTri> vtri;
	vtri.resize(3 * nb_triangles);

	for (int i = 0; i < nb_triangles; i++){
		uint32_t ind_v1 = m.indices[3*i];
		uint32_t ind_v2 = m.indices[3*i+1];
		uint32_t ind_v3 = m.indices[3*i+2];
		degrees[ind_v1] += 1;
		degrees[ind_v2] += 1;
		degrees[ind_v3] += 1;

	};

	//build offset
	offset[0] = degrees[0];
	for (int i = 1; i < nb_vertices; i++){
		offset[i] = offset[i-1] + degrees[i-1]; 
	};

	for (int i = 0; i < nb_triangles; i++){
		uint32_t ind_v1 = m.indices[3*i];
		uint32_t ind_v2 = m.indices[3*i+1];
		uint32_t ind_v3 = m.indices[3*i+2];

		//v1
		VTAdjacency::VTri vtri1;
		vtri1.next = ind_v2;
		vtri1.prev = ind_v3;
		vtri[offset[ind_v1]+degree_counter[ind_v1]] = vtri1;
		degree_counter[ind_v1] +=1;


		//v2
		VTAdjacency::VTri vtri2;
		vtri2 = {ind_v3, ind_v1};
		vtri[offset[ind_v2]+degree_counter[ind_v2]] = vtri2;
		degree_counter[ind_v2] +=1;

		//v3
		VTAdjacency::VTri vtri3;
		vtri3 = {ind_v1, ind_v2};
		vtri[offset[ind_v3] + degree_counter[ind_v3]] = vtri3;
		degree_counter[ind_v3] +=1;
	};
}



//__________mauvaise definition de vtri !!______________________________
// VTAdjacency::VTAdjacency(const Mesh &m)
// {
// 	//here my own implementation
// 	size_t nb_vertices = m.vertex_count();
// 	size_t nb_triangles = m.triangle_count();
// 	TArray<uint32_t> degrees(nb_vertices, 0);
// 	TArray<uint32_t> offset(nb_vertices, 0);
// 	TArray<VTri> vtri;
// 	vtri.resize(3 * nb_triangles);

// 	for (int i = 0; i < nb_triangles; i++){
// 		uint32_t ind_v1 = m.indices[3*i];
// 		uint32_t ind_v2 = m.indices[3*i+1];
// 		uint32_t ind_v3 = m.indices[3*i+2];
// 		degrees[ind_v1] += 1;
// 		degrees[ind_v2] += 1;
// 		degrees[ind_v3] += 1;

// 		//v1
// 		VTAdjacency::VTri vtri1;
// 		vtri1.next = ind_v2;
// 		vtri1.prev = ind_v3;

// 		//v2
// 		VTAdjacency::VTri vtri2;
// 		vtri2 = {ind_v3, ind_v1};

// 		//v3
// 		VTAdjacency::VTri vtri3;
// 		vtri3 = {ind_v1, ind_v2};

// 		vtri[3*i] = vtri1;
// 		vtri[3*i +1] = vtri2;
// 		vtri[3*i +2] = vtri3;
// 	};

	
// 	//build offset
// 	offset[0] = degrees[0];
// 	for (int i = 1; i < nb_vertices; i++){
// 		offset[i] = offset[i-1] + degrees[i-1]; 
// 	};

// }