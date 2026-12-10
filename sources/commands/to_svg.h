#ifndef COMMANDS_TO_SVG_H
#define COMMANDS_TO_SVG_H

#include "all.h"
#include "from_json.h"
#include "validate.h"

#include "fold_serialization/svg.h"

#define SVG_WRITE_ERROR "failed to write SVG file"

struct CommandToSVGArgs {
	const char* input;

	/* Options */
	const char* output;
	int frame;
	float scale;
	int seed;

	/* Vertices Options */
	int enable_vertices;
	int enable_vertices_indices;
	int disable_vertices_colors;
	float vertices_scale;

	/* Edges Options */
	int disable_edges;
	int enable_edges_indices;
	int enable_edges_fold_angles;
	int enable_edges_lengths;
	float edges_scale;

	/* Crease Colors */
	const char* B_color;
	const char* M_color;
	const char* V_color;
	const char* F_color;
	const char* U_color;
	const char* C_color;
	const char* J_color;

	/* Crease Scaling */
	float B_scale;
	float M_scale;
	float V_scale;
	float F_scale;
	float U_scale;
	float C_scale;
	float J_scale;

	/* Crease Ordering */
	int B_order;
	int M_order;
	int V_order;
	int F_order;
	int U_order;
	int C_order;
	int J_order;

	/* Faces Options */
	int disable_faces;
	int enable_faces_indices;
	int enable_faces_materials;
	float faces_scale;

	/* Image Options */
	float min_size;
	float grow_size;
	float stroke_width;
	float dash_scale;
	int printable;
};

static inline
void command_to_svg_args_default(struct CommandToSVGArgs* args) {
	struct FoldFileFrameToSVGParameters defaults;
	fold_file_frame_to_svg_parameters_default(&defaults);
	memset(args, 0, sizeof(*args));

	args->frame = 0;
	args->scale = defaults.scale;
	args->seed = defaults.abstract_seed;

	args->vertices_scale = defaults.vertices_scale;
	args->edges_scale = defaults.edges_annotations_scale;
	args->faces_scale = defaults.faces_annotations_scale;

	args->B_scale = defaults.B_scale;
	args->M_scale = defaults.M_scale;
	args->V_scale = defaults.V_scale;
	args->F_scale = defaults.F_scale;
	args->U_scale = defaults.U_scale;
	args->C_scale = defaults.C_scale;
	args->J_scale = defaults.J_scale;

	args->B_order = defaults.B_order;
	args->M_order = defaults.M_order;
	args->V_order = defaults.V_order;
	args->F_order = defaults.F_order;
	args->U_order = defaults.U_order;
	args->C_order = defaults.C_order;
	args->J_order = defaults.J_order;

	args->min_size = defaults.image_min_size;
	args->grow_size = defaults.image_grow_size;
	args->stroke_width = defaults.stroke_width;
	args->dash_scale = defaults.stroke_dash_scale;
}

static inline
Error _command_to_svg(FoldFile* file,
	const struct CommandToSVGArgs* args)
{
	struct FoldFileFrameToSVGParameters parameters;
	fold_file_frame_to_svg_parameters_default(&parameters);

	parameters.scale = REAL(args->scale);
	parameters.abstract_seed = USIZE(args->seed);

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

	parameters.B_scale = F32(args->B_scale);
	parameters.M_scale = F32(args->M_scale);
	parameters.V_scale = F32(args->V_scale);
	parameters.F_scale = F32(args->F_scale);
	parameters.U_scale = F32(args->U_scale);
	parameters.C_scale = F32(args->C_scale);
	parameters.J_scale = F32(args->J_scale);

	parameters.B_order = ISIZE(args->B_order);
	parameters.M_order = ISIZE(args->M_order);
	parameters.V_order = ISIZE(args->V_order);
	parameters.F_order = ISIZE(args->F_order);
	parameters.U_order = ISIZE(args->U_order);
	parameters.C_order = ISIZE(args->C_order);
	parameters.J_order = ISIZE(args->J_order);

	parameters.image_min_size = F32(args->min_size);
	parameters.image_grow_size = F32(args->grow_size);
	parameters.stroke_width = F32(args->stroke_width);

	parameters.enable_stroke_dash = BOOL(args->printable);
	parameters.stroke_dash_scale = REAL(args->dash_scale);

	parameters.enable_vertices = BOOL(args->enable_vertices);
	parameters.enable_vertices_index = BOOL(args->enable_vertices_indices);
	parameters.disable_vertices_color = BOOL(args->disable_vertices_colors);
	parameters.vertices_scale = REAL(args->vertices_scale);

	parameters.disable_edges = BOOL(args->disable_edges);
	parameters.enable_edges_index = BOOL(args->enable_edges_indices);
	parameters.enable_edges_fold_angle = BOOL(args->enable_edges_fold_angles);
	parameters.enable_edges_length = BOOL(args->enable_edges_lengths);
	parameters.edges_annotations_scale = REAL(args->edges_scale);

	parameters.disable_faces = BOOL(args->disable_faces);
	parameters.enable_faces_index = BOOL(args->enable_faces_indices);
	parameters.enable_faces_material = BOOL(args->enable_faces_materials);
	parameters.faces_annotations_scale = REAL(args->faces_scale);

	/* TODO: throw errors instead */
	usize frame = wrap_index_in_range(0,
		ISIZE(args->frame), 0, file->frames.size);

	Error result = fold_file_frame_to_svg(file, frame,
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
