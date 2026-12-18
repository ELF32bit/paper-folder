#ifndef COMMANDS_GENERATE_LFF6_H
#define COMMANDS_GENERATE_LFF6_H

#include "../all.h"
#include "../from/json.h"

#include "fold/generation/lff6.h"

struct CommandGenerateLFF6Args {
	struct FoldFileGenerateLFF6Parameters parameters;
};

static inline
void command_generate_lff6_args_default(struct CommandGenerateLFF6Args* args) {
	memset(args, 0, sizeof(*args));
	fold_file_generate_lff6_parameters_default(&args->parameters);
}

static inline
Error _command_generate_lff6(FoldFile* file,
	const struct CommandGenerateLFF6Args* args)
{
	TRY_OR_ELSE(
		fold_file_generate_lff6(file, &args->parameters),
			_command_all_print_error(ERROR_STRING(_result)));

	return OK;
}

static inline
Error execute_generate_lff6(const struct CommandGenerateLFF6Args* args) {
	FOLD_FILE_CREATE_OR_ELSE(file,
		_command_all_print_error(ERROR_STRING(_result)));

	TRY_OR_ELSE(
		_command_generate_lff6(&file, args),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_to_json_file(&file, NULL, false),
			fold_file_destroy(&file));

	fold_file_destroy(&file);
	return OK;
}

#endif /* COMMANDS_GENERATE_LFF6_H */