#ifndef FOLD_GENERATION_LFF_H
#define FOLD_GENERATION_LFF_H

#include "fold/specification/file.h"
#include "definitions/random.h"

struct FoldFileGenerateLFFParameters {
	usize min_boundary_vertices;
	usize max_boundary_vertices;
	usize min_interior_vertices;
	usize max_interior_vertices;
	real boundary_offset;
	real cell_size;
	real kawasaki_error;
	bool dual_maekawa;
	usize min_frames;
	usize max_frames;
	usize graph_seed;
	usize seed;
};

static inline
void fold_file_generate_lff_parameters_default(
	struct FoldFileGenerateLFFParameters* parameters)
{
	parameters->min_boundary_vertices = 4;
	parameters->max_boundary_vertices = 4;
	parameters->min_interior_vertices = 0;
	parameters->max_interior_vertices = 0;
	parameters->boundary_offset = 0.015625;
	parameters->cell_size = 0.015625;
	parameters->kawasaki_error = 10.0;
	parameters->dual_maekawa = false;
	parameters->min_frames = 0;
	parameters->max_frames = 0;
	parameters->graph_seed = 0;
	parameters->seed = 0;
}

Error fold_file_generate_lff(FoldFile* file,
	const struct FoldFileGenerateLFFParameters* parameters);

#endif /* FOLD_GENERATION_LFF_H */