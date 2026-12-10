#ifndef COMMANDS_GENERATE_H
#define COMMANDS_GENERATE_H

#include "all.h"
#include "to_svg.h"

#include "fold_generation/problems.h"

struct CommandGenerateArgs {
	struct FoldFileGenerateLocallyFlatFoldableParameters parameters;
};

static inline
void command_generate_args_default(struct CommandGenerateArgs* args) {
	memset(args, 0, sizeof(*args));
	fold_file_generate_locally_flat_foldable_parameters_default(
		&args->parameters);
}

static inline
Error _command_generate(FoldFile* file,
	const struct CommandGenerateArgs* args)
{
	TRY_OR_ELSE(
		fold_file_generate_locally_flat_foldable(file, &args->parameters),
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
