#ifndef COMMANDS_GENERATE_H
#define COMMANDS_GENERATE_H

#include "all.h"
#include "to_svg.h"

#include "fold_generation/problems.h"

struct CommandGenerateArgs {
	int min_boundary_vertices;
	int max_boundary_vertices;
	int min_interior_vertices;
	int max_interior_vertices;
	float boundary_offset;
	float cell_size;
	float kawasaki_error;
	int seed;
};

static inline
void command_generate_args_default(struct CommandGenerateArgs* args) {
	struct FoldFileGenerateLocallyFlatFoldableParameters defaults;
	fold_file_generate_locally_flat_foldable_parameters_default(&defaults);
	memset(args, 0, sizeof(*args));

	args->min_boundary_vertices = defaults.min_boundary_vertices;
	args->max_boundary_vertices = defaults.max_boundary_vertices;
	args->min_interior_vertices = defaults.min_interior_vertices;
	args->max_interior_vertices = defaults.max_interior_vertices;
	args->boundary_offset = defaults.boundary_offset;
	args->cell_size = defaults.cell_size;
	args->kawasaki_error = defaults.kawasaki_error;
	args->seed = defaults.seed;
}

static inline
Error _command_generate(FoldFile* file,
	const struct CommandGenerateArgs* args)
{
	struct FoldFileGenerateLocallyFlatFoldableParameters parameters;
	parameters.min_boundary_vertices = USIZE(args->min_boundary_vertices);
	parameters.max_boundary_vertices = USIZE(args->max_boundary_vertices);
	parameters.min_interior_vertices = USIZE(args->min_interior_vertices);
	parameters.max_interior_vertices = USIZE(args->max_interior_vertices);
	parameters.boundary_offset = REAL(args->boundary_offset);
	parameters.cell_size = REAL(args->cell_size);
	parameters.kawasaki_error = REAL(args->kawasaki_error);
	parameters.seed = USIZE(args->seed);

	TRY_OR_ELSE(
		fold_file_generate_locally_flat_foldable(file, &parameters),
			_command_all_print_error(ERROR_STRING(_result)));

	return OK;
}

static inline
Error execute_generate(const struct CommandGenerateArgs* args) {
	FOLD_FILE_CREATE_OR_ELSE(file,
		_command_all_print_error(ERROR_STRING(_result)));

	TRY_OR_ELSE(
		_command_generate(&file, args),
			fold_file_destroy(&file));

	struct CommandToSVGArgs svg_args;
	command_to_svg_args_default(&svg_args);

	TRY_OR_ELSE(
		_command_to_svg(&file, &svg_args),
			fold_file_destroy(&file));

	fold_file_destroy(&file);
	return OK;
}

#endif /* COMMANDS_GENERATE_H */
