#ifndef COMMANDS_VALIDATE_H
#define COMMANDS_VALIDATE_H

#include "all.h"
#include "from_json.h"

#include "fold_validation/file.h"

struct CommandValidateArgs {
	const char* input;

	/* Options */
	bool inherit;
	bool pipeable;
};

static inline
void command_validate_args_default(struct CommandValidateArgs* args) {
	memset(args, 0, sizeof(*args));
}

static inline
void _command_validate_print_success(const char* input) {
	fprintf(stdout,
		ANSI_COLOR_BOLD ANSI_COLOR_GREEN "VALID" ANSI_COLOR_RESET ":"
		" " ANSI_COLOR_BOLD ANSI_COLOR_WHITE "\"%s\"" ANSI_COLOR_RESET "\n",
			(input != NULL) ? input : "STDIN");
}

static inline
void _command_validate_print_failure(const char* input) {
	fprintf(stderr,
		ANSI_COLOR_BOLD ANSI_COLOR_RED "INVALID" ANSI_COLOR_RESET ":"
		" " ANSI_COLOR_BOLD ANSI_COLOR_WHITE "\"%s\"" ANSI_COLOR_RESET "\n",
			(input != NULL) ? input : "STDIN");
}

static inline
Error _command_validate(FoldFile* file,
	const struct CommandValidateArgs* args)
{
	STRING_CREATE(errors);
	bool is = false;

	if NOT(args->inherit) {
		TRY_OR_ELSE(
			fold_file_validate(file, &is, &errors),
				_command_all_print_error(ERROR_STRING(_result));
					string_destroy(&errors));
	} else {
		TRY_OR_ELSE(
			fold_file_validate_inherited(file, &is, &errors),
				_command_all_print_error(ERROR_STRING(_result));
					string_destroy(&errors));
	}

	if (is) {
		if (args->pipeable) {
			TRY_OR_ELSE(
				_command_to_json_file(file, NULL, false),
					string_destroy(&errors));
		} else {
			_command_validate_print_success(args->input);
		}
	} else {
		_command_validate_print_failure(args->input);
	}

	if (errors.data != NULL) {
		/* TODO: format validation errors */
		fwrite(errors.data, 1, errors.length, stderr);
	}

	string_destroy(&errors);
	return is ? OK : ERROR;
}

static inline
Error execute_validate(const struct CommandValidateArgs* args) {
	FOLD_FILE_CREATE_OR_ELSE(file,
		_command_all_print_error(ERROR_STRING(_result)));

	TRY_OR_ELSE(
		_command_from_json_file(&file, args->input),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_validate(&file, args),
			fold_file_destroy(&file));

	fold_file_destroy(&file);
	return OK;
}

#endif /* COMMANDS_VALIDATE_H */
