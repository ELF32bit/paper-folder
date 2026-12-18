#ifndef COMMANDS_TO_SVG_H
#define COMMANDS_TO_SVG_H

#include "../all.h"
#include "../from/json.h"
#include "../inspection/validate.h"
#include "../inspection/describe.h"

#include "fold/serialization/svg.h"

#define SVG_WRITE_ERROR "failed to write SVG file"

struct CommandToSVGArgs {
	const char* input;

	/* Options */
	const char* output;
	usize frame;

	/* Parameters */
	struct FoldFileFrameToSVGParameters parameters;

	/* Crease Colors */
	const char* B_color;
	const char* M_color;
	const char* V_color;
	const char* F_color;
	const char* U_color;
	const char* C_color;
	const char* J_color;

	/* Faces Options */
	const char* faces_default_color;
};

static inline
void command_to_svg_args_default(struct CommandToSVGArgs* args) {
	memset(args, 0, sizeof(*args));
	fold_file_frame_to_svg_parameters_default(&args->parameters);
}

static inline
Error _command_to_svg(FoldFile* file,
	const struct CommandToSVGArgs* args)
{
	if NOT(args->frame < file->frames.size) {
		_command_describe_print_frame_range_error(
			args->frame, file->frames.size);
		return ERROR;
	}

	struct FoldFileFrameToSVGParameters parameters = args->parameters;

	if (args->B_color != NULL)
		parameters.B_color = color_from_html(args->B_color);
	if (args->M_color != NULL)
		parameters.M_color = color_from_html(args->M_color);
	if (args->V_color != NULL)
		parameters.V_color = color_from_html(args->V_color);
	if (args->F_color != NULL)
		parameters.F_color = color_from_html(args->F_color);
	if (args->U_color != NULL)
		parameters.U_color = color_from_html(args->U_color);
	if (args->C_color != NULL)
		parameters.C_color = color_from_html(args->C_color);
	if (args->J_color != NULL)
		parameters.J_color = color_from_html(args->J_color);

	if (args->faces_default_color != NULL)
		parameters.faces_default_color =
			color_from_html(args->faces_default_color);

	Error result = fold_file_frame_to_svg(file, args->frame,
		(void*)args->output, &parameters);

	if IS_ERROR(result) {
		_command_all_print_error(
			ERROR_STRING_OR(result,
				SVG_WRITE_ERROR));
	}

	return result;
}

static inline
Error execute_to_svg(const struct CommandToSVGArgs* args) {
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
		_command_to_svg(&file, args),
			fold_file_destroy(&file));

	fold_file_destroy(&file);
	return OK;
}

#endif /* COMMANDS_TO_SVG_H */
