#ifndef COMMANDS_CLEAR_H
#define COMMANDS_CLEAR_H

#include "../all.h"
#include "../from/json.h"
#include "../inspection/annotate.h"

struct CommandClearArgs {
	const char* input;

	/* Options */
	const char* output;
	Array frames;

	/* Vertices Arrays */
	bool VC, VV, VE, VF;

	/* Vertices Extensions */
	bool VP;

	/* Edges Arrays */
	bool EV, EF, EA, EFA, EL, EO;

	/* Faces Arrays */
	bool FV, FE, FF, FO;

	/* Faces Extensions */
	bool FT, FT2, FN, FM;

	/* Extensions Arrays */
	bool PC, TC, T2C, NC, MN;
};

static inline
void command_clear_args_default(struct CommandClearArgs* args) {
	memset(args, 0, sizeof(*args));
}

static inline
void _command_clear_graph(FoldGraph* graph,
	const struct CommandClearArgs* args)
{
	if (args->VC) array_recreate(&graph->VC);
	if (args->VV) array2_recreate(&graph->VV);
	if (args->VE) array2_recreate(&graph->VE);
	if (args->VF) array2_recreate(&graph->VF);
	if (args->EV) array_recreate(&graph->EV);
	if (args->EF) array2_recreate(&graph->EF);
	if (args->EA) array_recreate(&graph->EA);
	if (args->EFA) array_recreate(&graph->EFA);
	if (args->EL) array_recreate(&graph->EL);
	if (args->EO) array_recreate(&graph->EO);
	if (args->FV) array2_recreate(&graph->FV);
	if (args->FE) array2_recreate(&graph->FE);
	if (args->FF) array2_recreate(&graph->FF);
	if (args->FO) array_recreate(&graph->FO);

	if (args->PC) array_recreate(&graph->PC);
	if (args->TC) array_recreate(&graph->TC);
	if (args->T2C) array_recreate(&graph->T2C);
	if (args->NC) array_recreate(&graph->NC);
	if (args->MN) array_recreate(&graph->MN);
	if (args->VP) array_recreate(&graph->VP);
	if (args->FT) array2_recreate(&graph->FT);
	if (args->FT2) array2_recreate(&graph->FT2);
	if (args->FN) array2_recreate(&graph->FN);
	if (args->FM) array_recreate(&graph->FM);
}

static inline
Error _command_clear(FoldFile* file,
	const struct CommandClearArgs* args)
{
	TRY(_command_annotate_validate_frames_range(file, &args->frames));
	if (args->frames.size == 0) {
		ARRAY_FOR_EACH(&file->frames, _, FoldFrame*, frame) {
			_command_clear_graph(&frame->graph, args);
		}
	} else {
		ARRAY_FOR_EACH(&args->frames, _, usize*, index) {
			FoldFrame* frame = array_get(&file->frames, *index);
			_command_clear_graph(&frame->graph, args);
		}
	}
	return OK;
}

static inline
Error execute_clear(const struct CommandClearArgs* args) {
	FOLD_FILE_CREATE_OR_ELSE(file,
		_command_all_print_error(ERROR_STRING(_result)));

	TRY_OR_ELSE(
		_command_from_json_file(&file, args->input),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_clear(&file, args),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_to_json_file(&file, args->output, false),
			fold_file_destroy(&file));

	fold_file_destroy(&file);
	return OK;
}

#endif /* COMMANDS_CLEAR_H */
