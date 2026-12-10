#ifndef COMMANDS_CLEAR_H
#define COMMANDS_CLEAR_H

#include "all.h"
#include "from_json.h"

struct CommandClearArgs {
	const char* input;

	/* Options */
	const char* output;
	Array frames;

	/* Vertices Arrays */
	int VC, VE, VF;

	/* Vertices Extensions */
	int VP;

	/* Edges Arrays */
	int EV, EF, EA, EFA, EL, EO;

	/* Faces Arrays */
	int FV, FE, FF, FO;

	/* Faces Extensions */
	int FT, FT2, FN, FM;

	/* Extensions Arrays */
	int PC, TC, T2C, NC, MN;
};

static inline
void command_clear_args_default(struct CommandClearArgs* args) {
	memset(args, 0, sizeof(*args));
}

static inline
void _command_clear_graph(FoldGraph* graph,
	const struct CommandClearArgs* args)
{
	if (BOOL(args->VC)) array_recreate(&graph->VC);
	if (BOOL(args->VE)) array2_recreate(&graph->VE);
	if (BOOL(args->VF)) array2_recreate(&graph->VF);
	if (BOOL(args->EV)) array_recreate(&graph->EV);
	if (BOOL(args->EF)) array2_recreate(&graph->EF);
	if (BOOL(args->EA)) array_recreate(&graph->EA);
	if (BOOL(args->EFA)) array_recreate(&graph->EFA);
	if (BOOL(args->EL)) array_recreate(&graph->EL);
	if (BOOL(args->EO)) array_recreate(&graph->EO);
	if (BOOL(args->FV)) array2_recreate(&graph->FV);
	if (BOOL(args->FE)) array2_recreate(&graph->FE);
	if (BOOL(args->FF)) array2_recreate(&graph->FF);
	if (BOOL(args->FO)) array_recreate(&graph->FO);

	if (BOOL(args->PC)) array_recreate(&graph->PC);
	if (BOOL(args->TC)) array_recreate(&graph->TC);
	if (BOOL(args->T2C)) array_recreate(&graph->T2C);
	if (BOOL(args->NC)) array_recreate(&graph->NC);
	if (BOOL(args->MN)) array_recreate(&graph->MN);
	if (BOOL(args->FT)) array2_recreate(&graph->FT);
	if (BOOL(args->FT2)) array2_recreate(&graph->FT2);
	if (BOOL(args->FN)) array2_recreate(&graph->FN);
	if (BOOL(args->FM)) array_recreate(&graph->FM);
}

static inline
Error _command_clear(FoldFile* file,
	const struct CommandClearArgs* args)
{
	if (args->frames.size == 0) {
		ARRAY_FOR_EACH(&file->frames, index, FoldFrame*, frame) {
			_command_clear_graph(&frame->graph, args);
		}
	} else {
		/* TODO: range check */
		ARRAY_FOR_EACH(&args->frames, _, int*, index) {
			FoldFrame* frame = array_get(&file->frames, USIZE(*index));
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
