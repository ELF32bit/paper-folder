#ifndef FOLD_GENERATION_LFF6_H
#define FOLD_GENERATION_LFF6_H

#include "fold/specification/file.h"
#include "definitions/random.h"

struct FoldFileGenerateLFF6Parameters {
	usize columns, rows;
	bool dual_maekawa;
	usize min_frames;
	usize max_frames;
	usize seed;
};

static inline
void fold_file_generate_lff6_parameters_default(
	struct FoldFileGenerateLFF6Parameters* parameters)
{
	parameters->columns = 4;
	parameters->rows = 4;
	parameters->dual_maekawa = false;
	parameters->max_frames = 0;
	parameters->seed = 0;
}

Error fold_file_generate_lff6(FoldFile* file,
	const struct FoldFileGenerateLFF6Parameters* parameters);

#endif /* FOLD_GENERATION_LFF6_H */