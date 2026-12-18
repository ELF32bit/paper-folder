#ifndef COMMANDS_TO_OBJ_H
#define COMMANDS_TO_OBJ_H

#include "../all.h"
#include "../from/json.h"
#include "../inspection/validate.h"

#include "fold/serialization/obj.h"

#define OBJ_WRITE_ERROR "failed to write OBJ file"

struct CommandToOBJArgs {
	const char* input;

	/* Options */
	const char* output;

	/* Parameters */
	struct FoldFileToOBJParameters parameters;
};

static inline
void command_to_obj_args_default(struct CommandToOBJArgs* args) {
	memset(args, 0, sizeof(*args));
	fold_file_to_obj_parameters_default(&args->parameters);
}

static inline
Error _command_to_obj(FoldFile* file,
	const struct CommandToOBJArgs* args)
{
	Error result = fold_file_to_obj(file,
		(void*)args->output, &args->parameters);

	if IS_ERROR(result) {
		_command_all_print_error(
			ERROR_STRING_OR(result,
				OBJ_WRITE_ERROR));
	}

	return result;
}

static inline
Error execute_to_obj(const struct CommandToOBJArgs* args) {
	FOLD_FILE_CREATE_OR_ELSE(file,
		_command_all_print_error(ERROR_STRING(_result)));

	TRY_OR_ELSE(
		_command_from_json_file(&file, args->input),
			fold_file_destroy(&file));

	bool is_valid = true;
	TRY_OR_ELSE(
		fold_file_validate(&file, &is_valid, NULL),
			fold_file_destroy(&file));

	if NOT(is_valid) {
		_command_validate_print_failure(args->input);
		fold_file_destroy(&file);
		return ERROR;
	}

	TRY_OR_ELSE(
		_command_to_obj(&file, args),
			fold_file_destroy(&file));

	fold_file_destroy(&file);
	return OK;
}

#endif /* COMMANDS_TO_OBJ_H */
