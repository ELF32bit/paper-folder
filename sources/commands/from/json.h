#ifndef COMMANDS_FROM_JSON_H
#define COMMANDS_FROM_JSON_H

#include "../all.h"

#include "fold/deserialization/json.h"
#include "fold/serialization/json.h"

#include <yyjson.h>

#define JSON_READ_FLAGS \
	YYJSON_READ_ALLOW_COMMENTS | \
	YYJSON_READ_ALLOW_EXT_NUMBER | \
	YYJSON_READ_ALLOW_SINGLE_QUOTED_STR | \
	YYJSON_READ_ALLOW_TRAILING_COMMAS

#define JSON_WRITE_FLAGS \
	YYJSON_WRITE_NEWLINE_AT_END

#define JSON_READ_ERROR "failed to read FOLD file"
#define JSON_WRITE_ERROR "failed to write FOLD file"

struct CommandFromJSONArgs {
	const char* input;

	/* Options */
	const char* output;
	bool pretty;
};

static inline
void command_from_json_args_default(struct CommandFromJSONArgs* args) {
	memset(args, 0, sizeof(*args));
}

static inline
Error _command_from_json_file(FoldFile* file,
	const char* NULLABLE(filename))
{
	yyjson_read_err json_errors;
	yyjson_doc* json;

	if (filename != NULL) {
		json = yyjson_read_file(filename,
			JSON_READ_FLAGS, NULL, &json_errors);
	} else {
		json = yyjson_read_fp(stdin,
			JSON_READ_FLAGS, NULL, &json_errors);
	}

	if (json == NULL) {
		_command_all_print_error(json_errors.msg);
		return ERROR;
	}

	yyjson_val* object = yyjson_doc_get_root(json);
	Error result = fold_file_from_json(file, json, object);

	if IS_ERROR(result) {
		_command_all_print_error(
			ERROR_STRING_OR(result,
				JSON_READ_ERROR));
	}

	yyjson_doc_free(json);
	return result;
}

static inline
Error _command_to_json_file(const FoldFile* file,
	const char* NULLABLE(filename), bool pretty)
{
	yyjson_write_flag flags = JSON_WRITE_FLAGS;
	if (pretty) flags = flags | YYJSON_WRITE_PRETTY;

	yyjson_mut_doc* json = yyjson_mut_doc_new(NULL);
	if (json == NULL) {
		_command_all_print_error(JSON_WRITE_ERROR);
		return ERROR;
	}

	yyjson_mut_val* object = yyjson_mut_obj(json);
	if (object == NULL) {
		yyjson_mut_doc_free(json);
		_command_all_print_error(JSON_WRITE_ERROR);
		return ERROR;
	}

	yyjson_mut_doc_set_root(json, object);
	Error result = fold_file_to_json(file, json, object);

	if IS_ERROR(result) {
		yyjson_mut_doc_free(json);
		_command_all_print_error(
			ERROR_STRING_OR(result,
				JSON_WRITE_ERROR));
		return result;
	}

	yyjson_write_err json_errors;
	bool success = true;

	if (filename != NULL) {
		success = yyjson_mut_write_file(filename,
			json, flags, NULL, &json_errors);
	} else {
		success = yyjson_mut_write_fp(stdout,
			json, flags, NULL, &json_errors);
	}

	yyjson_mut_doc_free(json);
	if NOT(success) {
		_command_all_print_error(json_errors.msg);
		return ERROR;
	}

	return OK;
}

static inline
Error execute_from_json(const struct CommandFromJSONArgs* args) {
	FOLD_FILE_CREATE_OR_ELSE(file,
		_command_all_print_error(ERROR_STRING(_result)));

	TRY_OR_ELSE(
		_command_from_json_file(&file, args->input),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_to_json_file(&file, args->output, BOOL(args->pretty)),
			fold_file_destroy(&file));

	fold_file_destroy(&file);
	return OK;
}

#endif /* COMMANDS_FROM_JSON_H */