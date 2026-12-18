#ifndef FOLD_GENERATION_LFF4_H
#define FOLD_GENERATION_LFF4_H

#include "fold/specification/file.h"
#include "definitions/random.h"

struct FoldFileGenerateLFF4Parameters {
	usize columns, rows;
	bool dual_maekawa;
	usize min_frames;
	usize max_frames;
	usize seed;
};

static inline
void fold_file_generate_lff4_parameters_default(
	struct FoldFileGenerateLFF4Parameters* parameters)
{
	parameters->columns = 4;
	parameters->rows = 4;
	parameters->dual_maekawa = false;
	parameters->max_frames = 0;
	parameters->seed = 0;
}

Error fold_file_generate_lff4(FoldFile* file,
	const struct FoldFileGenerateLFF4Parameters* parameters);

#endif /* FOLD_GENERATION_LFF4_H */