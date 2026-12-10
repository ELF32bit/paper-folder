#ifndef COMMANDS_TO_OBJ_H
#define COMMANDS_TO_OBJ_H

#include "all.h"
#include "from_json.h"
#include "validate.h"

#include "fold_serialization/obj.h"

#define OBJ_WRITE_ERROR "failed to write OBJ file"

struct CommandToOBJArgs {
	const char* input;

	/* Options */
	const char* output;
	float scale;
	int seed;

	/* Compatibility Options */
	int enable_groups;
	int disable_colors;
	int enable_weights;
	int disable_textures;
	int disable_normals;
	int disable_materials;
	int disable_lines;
	int disable_faces;
	int disable_comments;
};

static inline
void command_to_obj_args_default(struct CommandToOBJArgs* args) {
	memset(args, 0, sizeof(*args));
	args->scale = 1.0;
	args->seed = 0;
}

static inline
Error _command_to_obj(FoldFile* file,
	const struct CommandToOBJArgs* args)
{
	struct FoldFileToOBJParameters parameters;
	parameters.scale = REAL(args->scale);
	parameters.abstract_seed = USIZE(args->seed);
	parameters.enable_groups = BOOL(args->enable_groups);
	parameters.disable_colors = BOOL(args->disable_colors);
	parameters.enable_weights = BOOL(args->enable_weights);
	parameters.disable_textures = BOOL(args->disable_textures);
	parameters.disable_normals = BOOL(args->disable_normals);
	parameters.disable_materials = BOOL(args->disable_materials);
	parameters.disable_lines = BOOL(args->disable_lines);
	parameters.disable_faces = BOOL(args->disable_faces);
	parameters.disable_comments = BOOL(args->disable_comments);

	Error result = fold_file_to_obj(file,
		(void*)args->output, &parameters);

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
