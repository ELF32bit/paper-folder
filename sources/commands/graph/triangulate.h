#ifndef COMMANDS_TRIANGULATE_H
#define COMMANDS_TRIANGULATE_H

#include "../all.h"
#include "../from/json.h"
#include "../inspection/annotate.h"

#include "fold/graph/faces.h"

struct CommandTriangulateArgs {
	const char* input;

	/* Options */
	const char* output;
	Array frames;
};

static inline
void command_triangulate_args_default(struct CommandTriangulateArgs* args) {
	memset(args, 0, sizeof(*args));
}

static inline
Error _command_triangulate_graph(FoldGraph* graph,
	const struct CommandTriangulateArgs* args)
{
	/* TODO: improve triangulate function */
	(void)args;

	TRY_OR_ELSE(
		fold_graph_FV_triangulate(graph),
			_command_all_print_error(ERROR_STRING(_result)));

	return OK;
}

static inline
Error _command_triangulate(FoldFile* file,
	const struct CommandTriangulateArgs* args)
{
	TRY(_command_annotate_validate_frames_range(file, &args->frames));
	if (args->frames.size == 0) {
		ARRAY_FOR_EACH(&file->frames, _, FoldFrame*, frame) {
			TRY(_command_triangulate_graph(&frame->graph, args));
		}
	} else {
		ARRAY_FOR_EACH(&args->frames, _, usize*, index) {
			FoldFrame* frame = array_get(&file->frames, *index);
			TRY(_command_triangulate_graph(&frame->graph, args));
		}
	}
	return OK;
}

static inline
Error execute_triangulate(const struct CommandTriangulateArgs* args) {
	FOLD_FILE_CREATE_OR_ELSE(file,
		_command_all_print_error(ERROR_STRING(_result)));

	TRY_OR_ELSE(
		_command_from_json_file(&file, args->input),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_triangulate(&file, args),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_to_json_file(&file, args->output, false),
			fold_file_destroy(&file));

	fold_file_destroy(&file);
	return OK;
}

#endif /* COMMANDS_TRIANGULATE_H */
