#ifndef COMMANDS_FROM_OBJ_H
#define COMMANDS_FROM_OBJ_H

#include "all.h"
#include "from_json.h"

#include "fold_deserialization/obj.h"

#define OBJ_READ_ERROR "failed to read OBJ file"

struct CommandFromOBJArgs {
	const char* input;

	/* Options */
	const char* output;

	/* Parameters */
	struct FoldFileFromOBJParameters parameters;
};

static inline
void command_from_obj_args_default(struct CommandFromOBJArgs* args) {
	memset(args, 0, sizeof(*args));
	fold_file_from_obj_parameters_default(&args->parameters);
}

static inline
Error _command_from_obj_file(FoldFile* file,
	const struct CommandFromOBJArgs* args)
{
	STRING_CREATE(string);
	Error result = string_from_file(&string, args->input);

	if (IS_ERROR(result)) {
		string_destroy(&string);
		_command_all_print_error(OBJ_READ_ERROR);
		return ERROR;
	}

	if (string.data != NULL) {
		result = fold_file_from_obj(file,
			(void*)(&string), &args->parameters);
	}

	if IS_ERROR(result) {
		_command_all_print_error(
			ERROR_STRING_OR(result,
				OBJ_READ_ERROR));
	}

	string_destroy(&string);
	return result;
}

static inline
Error execute_from_obj(const struct CommandFromOBJArgs* args) {
	FOLD_FILE_CREATE_OR_ELSE(file,
		_command_all_print_error(ERROR_STRING(_result)));

	TRY_OR_ELSE(
		_command_from_obj_file(&file, args),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_to_json_file(&file, args->output, false),
			fold_file_destroy(&file));

	fold_file_destroy(&file);
	return OK;
}

#endif /* COMMANDS_FROM_OBJ_H */
