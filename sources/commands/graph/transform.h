#ifndef COMMANDS_TRANSFORM_H
#define COMMANDS_TRANSFORM_H

#include "../all.h"
#include "../from/json.h"
#include "../inspection/annotate.h"

#include "fold/graph/coordinates.h"

struct CommandTransformArgs {
	const char* input;

	/* Options */
	const char* output;
	Array frames;

	/* Coordinates*/
	bool two_dimensional;
	bool three_dimensional;

	/* Transform */
	real tx, ty, tz;
	real rx, ry, rz;
	real sx, sy, sz;
};

static inline
void command_transform_args_default(struct CommandTransformArgs* args) {
	memset(args, 0, sizeof(*args));
	args->sx = 1.0;
	args->sy = 1.0;
	args->sz = 1.0;
}

static inline
Error _command_transform_graph(FoldGraph* graph,
	const struct CommandTransformArgs* args)
{
	if (args->three_dimensional) {
		TRY(fold_graph_convert3(graph));
	} else if (args->two_dimensional) {
		TRY(fold_graph_convert2(graph));
	}

	Vector3 translate = vector3_from_components(args->tx, args->ty, args->tz);
	Vector3 rotation = vector3_from_components(args->rx, args->ry, args->rz);
	Vector3 scale = vector3_from_components(args->sx, args->sy, args->sz);

	Matrix4x3 transform = matrix4x3_from_basis_and_origin(
		matrix3x3_multiply(
			matrix3x3_from_rotation_degrees(rotation),
			matrix3x3_from_scale(scale)),
		translate);

	fold_graph_transform3(graph, transform);
	return OK;
}

static inline
Error _command_transform(FoldFile* file,
	const struct CommandTransformArgs* args)
{
	TRY(_command_annotate_validate_frames_range(file, &args->frames));
	if (args->frames.size == 0) {
		ARRAY_FOR_EACH(&file->frames, _, FoldFrame*, frame) {
			TRY(_command_transform_graph(&frame->graph, args));
		}
	} else {
		ARRAY_FOR_EACH(&args->frames, _, usize*, index) {
			FoldFrame* frame = array_get(&file->frames, *index);
			TRY(_command_transform_graph(&frame->graph, args));
		}
	}
	return OK;
}

static inline
Error execute_triangulate(const struct CommandTransformArgs* args) {
	FOLD_FILE_CREATE_OR_ELSE(file,
		_command_all_print_error(ERROR_STRING(_result)));

	TRY_OR_ELSE(
		_command_from_json_file(&file, args->input),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_transform(&file, args),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_to_json_file(&file, args->output, false),
			fold_file_destroy(&file));

	fold_file_destroy(&file);
	return OK;
}

#endif /* COMMANDS_TRANSFORM_H */