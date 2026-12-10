#ifndef COMMANDS_DESCRIBE_H
#define COMMANDS_DESCRIBE_H

#include "all.h"
#include "from_json.h"

struct CommandDescribeArgs {
	const char* input;

	/* Options */
	Array frames;
	int inherit;
	int all;
	int reverse;
};

static inline
void command_describe_args_default(struct CommandDescribeArgs* args) {
	memset(args, 0, sizeof(*args));
}

static inline
Error _command_describe(FoldFile* file,
	const struct CommandDescribeArgs* args)
{
	/* TODO: implement */
	return OK;
}

static inline
Error execute_describe(const struct CommandDescribeArgs* args) {
	FOLD_FILE_CREATE_OR_ELSE(file,
		_command_all_print_error(ERROR_STRING(_result)));

	TRY_OR_ELSE(
		_command_from_json_file(&file, args->input),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_describe(&file, args),
			fold_file_destroy(&file));

	fold_file_destroy(&file);
	return OK;
}

#endif /* COMMANDS_DESCRIBE_H */
