#pragma once
#include <stdint.h>

#include "array.h"
#include "vec3.h"

struct Mesh {
	TArray<Vec3> positions;
	TArray<uint32_t> indices;
	TArray<float> attr;   //we will use that later, for example solution of PDE at this point, you could add as many attr as you want
	// could f.ex. also be a boolean that says if it is a boundary vertex or not
	size_t vertex_count() const { return positions.size; }
	size_t index_count() const { return indices.size; }
	size_t triangle_count() const { return indices.size / 3; }
};
