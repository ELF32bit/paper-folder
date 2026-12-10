#ifndef FOLD_GENERATION_H
#define FOLD_GENERATION_H

#include "fold_specification/file.h"
#include "definitions/random.h"

struct FoldFileGenerateLocallyFlatFoldableParameters {
	usize min_boundary_vertices;
	usize max_boundary_vertices;
	usize min_interior_vertices;
	usize max_interior_vertices;
	real boundary_offset;
	real cell_size;
	real kawasaki_error;
	usize seed;
};

static inline
void fold_file_generate_locally_flat_foldable_parameters_default(
	struct FoldFileGenerateLocallyFlatFoldableParameters* parameters)
{
	parameters->min_boundary_vertices = 4;
	parameters->max_boundary_vertices = 4;
	parameters->min_interior_vertices = 0;
	parameters->max_interior_vertices = 0;
	parameters->boundary_offset = 0.015625;
	parameters->cell_size = 0.015625;
	parameters->kawasaki_error = 1.0;
	parameters->seed = 0;
}

/* TODO: This method is a gold mine for mathematical optimizations */
Error fold_file_generate_locally_flat_foldable(FoldFile* file,
	const struct FoldFileGenerateLocallyFlatFoldableParameters* parameters);

#endif /* FOLD_GENERATION_H */