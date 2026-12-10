#ifndef COMMANDS_FROM_SVG_H
#define COMMANDS_FROM_SVG_H

#include "all.h"
#include "from_json.h"

#include "fold_deserialization/svg.h"

#include <nanosvg.h>

#define SVG_READ_ERROR "failed to read SVG file"

struct CommandFromSVGArgs {
	const char* input;

	/* Options */
	const char* output;
	float scale;
	float flatness;
	float min_length;
	int triangulate;

	/* Crease Colors */
	const char* B_color;
	const char* M_color;
	const char* V_color;
	const char* F_color;
	const char* U_color;
	const char* C_color;
	const char* J_color;

	/* Image Options */
	const char* units;
	float dpi;
};

static inline
void command_from_svg_args_default(struct CommandFromSVGArgs* args) {
	struct FoldFileFrameFromSVGParameters defaults;
	fold_file_frame_from_svg_parameters_default(&defaults);
	memset(args, 0, sizeof(*args));

	args->scale = defaults.scale;
	args->flatness = defaults.flatness;
	args->min_length = defaults.min_segment_length;
	args->triangulate = defaults.triangulate;

	args->units = defaults.image_units;
	args->dpi = defaults.image_dpi;
}

static inline
Error _command_from_svg_file(FoldFile* file,
	const struct CommandFromSVGArgs* args)
{
	struct FoldFileFrameFromSVGParameters parameters;
	fold_file_frame_from_svg_parameters_default(&parameters);

	parameters.image_units = args->units;
	parameters.image_dpi = F32(args->dpi);
	parameters.scale = REAL(args->scale);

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

	parameters.flatness = REAL(args->flatness);
	parameters.min_segment_length = REAL(args->min_length);
	parameters.triangulate = BOOL(args->triangulate);

	NSVGimage* image = NULL;
	if (args->input != NULL) {
		image = nsvgParseFromFile(args->input,
			parameters.image_units,
			parameters.image_dpi);
	} else {
		STRING_CREATE(string);
		Error result = string_from_file(&string, args->input);

		if (IS_ERROR(result)) {
			string_destroy(&string);
			_command_all_print_error(SVG_READ_ERROR);
			return ERROR;
		}

		if (string.data != NULL) {
			image = nsvgParse(string.data,
				parameters.image_units,
				parameters.image_dpi);
		}

		string_destroy(&string);
	}

	if (image == NULL) {
		_command_all_print_error(SVG_READ_ERROR);
		return ERROR;
	}

	Error result = fold_file_frame_from_svg(file, 0,
		(void*)image, &parameters);

	if IS_ERROR(result) {
		_command_all_print_error(
			ERROR_STRING_OR(result,
				SVG_READ_ERROR));
	}

	nsvgDelete(image);
	return result;
}

static inline
Error execute_from_svg(const struct CommandFromSVGArgs* args) {
	FOLD_FILE_CREATE_OR_ELSE(file,
		_command_all_print_error(ERROR_STRING(_result)));

	TRY_OR_ELSE(
		_command_from_svg_file(&file, args),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_to_json_file(&file, args->output, false),
			fold_file_destroy(&file));

	fold_file_destroy(&file);
	return OK;
}

#endif /* COMMANDS_FROM_SVG_H */
