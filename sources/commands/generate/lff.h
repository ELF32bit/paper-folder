#ifndef COMMANDS_GENERATE_LFF_H
#define COMMANDS_GENERATE_LFF_H

#include "../all.h"
#include "../from/json.h"

#include "fold/generation/lff.h"

struct CommandGenerateLFFArgs {
	struct FoldFileGenerateLFFParameters parameters;
};

static inline
void command_generate_lff_args_default(struct CommandGenerateLFFArgs* args) {
	memset(args, 0, sizeof(*args));
	fold_file_generate_lff_parameters_default(&args->parameters);
}

static inline
Error _command_generate_lff(FoldFile* file,
	const struct CommandGenerateLFFArgs* args)
{
	TRY_OR_ELSE(
		fold_file_generate_lff(file, &args->parameters),
			_command_all_print_error(ERROR_STRING(_result)));

	return OK;
}

static inline
Error execute_generate_lff(const struct CommandGenerateLFFArgs* args) {
	FOLD_FILE_CREATE_OR_ELSE(file,
		_command_all_print_error(ERROR_STRING(_result)));

	TRY_OR_ELSE(
		_command_generate_lff(&file, args),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_to_json_file(&file, NULL, false),
			fold_file_destroy(&file));

	fold_file_destroy(&file);
	return OK;
}

#endif /* COMMANDS_GENERATE_LFF_H */
