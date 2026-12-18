#ifndef COMMANDS_DESCRIBE_H
#define COMMANDS_DESCRIBE_H

#include "../all.h"
#include "../from/json.h"

#include "fold/validation/file.h"

struct CommandDescribeArgs {
	const char* input;

	/* Options */
	Array frames;
	bool inherit;
	bool all;
	bool reverse;
};

static inline
void command_describe_args_default(struct CommandDescribeArgs* args) {
	memset(args, 0, sizeof(*args));
}

static inline
void _command_describe_print_frame_range_error(usize index, usize end) {
	fprintf(stderr,
		ANSI_COLOR_BOLD ANSI_COLOR_RED "ERROR" ANSI_COLOR_RESET ":"
		" " ANSI_COLOR_RED "frame %zu is not within 0-%zu range"
		ANSI_COLOR_RESET "\n", index, (end - 1));
}

static inline
void _command_describe_graph(const FoldGraph* graph) {
	bool VC = (graph->VC.size != 0);
	bool VV = (graph->VV.size != 0);
	bool VE = (graph->VE.size != 0);
	bool VF = (graph->VF.size != 0);
	bool EV = (graph->EV.size != 0);
	bool EF = (graph->EF.size != 0);
	bool EA = (graph->EA.size != 0);
	bool EFA = (graph->EFA.size != 0);
	bool EL = (graph->EL.size != 0);
	bool EO = (graph->EO.size != 0);
	bool FV = (graph->FV.size != 0);
	bool FE = (graph->FE.size != 0);
	bool FF = (graph->FF.size != 0);
	bool FO = (graph->FO.size != 0);

	bool PC = (graph->extensions.PC.size != 0);
	bool TC = (graph->extensions.TC.size != 0);
	bool T2C = (graph->extensions.T2C.size != 0);
	bool NC = (graph->extensions.NC.size != 0);
	bool MN = (graph->extensions.MN.size != 0);
	bool VP = (graph->extensions.VP.size != 0);
	bool FT = (graph->extensions.FT.size != 0);
	bool FT2 = (graph->extensions.FT2.size != 0);
	bool FN = (graph->extensions.FN.size != 0);
	bool FM = (graph->extensions.FM.size != 0);

	if NOT(
		VC || VV || VE || VF ||
		EV || EF || EA || EFA || EL || EO ||
		FV || FE || FF || FO ||
		PC || TC || T2C || NC || MN ||
		VP || FT || FT2 || FN || FM) {
		return;
	}

	printf(ANSI_COLOR_GRAY "frame_graph" ANSI_COLOR_RESET ": ");
	bool is_first = true;

#define PRINT_ARRAY(array) \
	if (array) { \
		if NOT(is_first) printf(", "); \
		printf(ANSI_COLOR_BOLD #array ANSI_COLOR_RESET); \
		is_first = false; \
	}

	PRINT_ARRAY(VC);
	PRINT_ARRAY(VV);
	PRINT_ARRAY(VE);
	PRINT_ARRAY(VF);
	PRINT_ARRAY(EV);
	PRINT_ARRAY(EF);
	PRINT_ARRAY(EA);
	PRINT_ARRAY(EFA);
	PRINT_ARRAY(EL);
	PRINT_ARRAY(EO);
	PRINT_ARRAY(FV);
	PRINT_ARRAY(FE);
	PRINT_ARRAY(FF);
	PRINT_ARRAY(FO);

	PRINT_ARRAY(PC);
	PRINT_ARRAY(TC);
	PRINT_ARRAY(T2C);
	PRINT_ARRAY(NC);
	PRINT_ARRAY(MN);
	PRINT_ARRAY(VP);
	PRINT_ARRAY(FT);
	PRINT_ARRAY(FT2);
	PRINT_ARRAY(FN);
	PRINT_ARRAY(FM);

#undef PRINT_ARRAY
	printf("\n");
}

static inline
Error _command_describe_frame(const FoldFile* file, usize index,
	const struct CommandDescribeArgs* args, bool is_valid)
{
	FoldFrame* frame = array_get(&file->frames, index);
	printf(ANSI_COLOR_GRAY "frame:%zu" ANSI_COLOR_RESET "\n", index);

	if (frame->author.length != 0) {
		printf(ANSI_COLOR_GRAY "frame_author" ANSI_COLOR_RESET ":");
		printf(" " ANSI_COLOR_BOLD);
		fwrite(frame->author.data, 1, frame->author.length, stdout);
		printf(ANSI_COLOR_RESET "\n");
	}

	if (frame->title.length != 0) {
		printf(ANSI_COLOR_GRAY "frame_title" ANSI_COLOR_RESET ":");
		printf(" " ANSI_COLOR_BOLD);
		fwrite(frame->title.data, 1, frame->title.length, stdout);
		printf(ANSI_COLOR_RESET "\n");
	}

	if (frame->description.length != 0) {
		printf(ANSI_COLOR_GRAY "frame_description" ANSI_COLOR_RESET ":");
		printf(" " ANSI_COLOR_BOLD);
		fwrite(frame->description.data, 1, frame->description.length, stdout);
		printf(ANSI_COLOR_RESET "\n");
	}

	if (frame->classes.size != 0) {
		printf(ANSI_COLOR_GRAY "frame_classes" ANSI_COLOR_RESET ": ");
		ARRAY_FOR_EACH(&frame->classes, i, char*, class) {
			printf(ANSI_COLOR_BOLD "%s" ANSI_COLOR_RESET, class);
			if (i != (frame->classes.size - 1)) printf(", ");
		}
		printf("\n");
	}

	if (frame->attributes.size != 0) {
		printf(ANSI_COLOR_GRAY "frame_attributes" ANSI_COLOR_RESET ": ");
		ARRAY_FOR_EACH(&frame->attributes, i, char*, attribute) {
			printf(ANSI_COLOR_BOLD "%s" ANSI_COLOR_RESET, attribute);
			if (i != (frame->attributes.size - 1)) printf(", ");
		}
		printf("\n");
	}

	_command_describe_graph(&frame->graph);

	if (frame->unit.length != 0) {
		printf(ANSI_COLOR_GRAY "frame_unit" ANSI_COLOR_RESET ":");
		printf(" " ANSI_COLOR_BOLD);
		fwrite(frame->unit.data, 1, frame->unit.length, stdout);
		printf(ANSI_COLOR_RESET "\n");
	}

	if (NOT(args->inherit) || NOT(is_valid)) {
		if (frame->parent != FOLD_FRAME_PARENT_NONE) {
			printf(ANSI_COLOR_GRAY "frame_parent" ANSI_COLOR_RESET ":"
				" " ANSI_COLOR_BOLD "%zu" ANSI_COLOR_RESET "\n",
					frame->parent);
		}

		if (frame->inherit) {
			printf(ANSI_COLOR_GRAY "frame_inherit" ANSI_COLOR_RESET ":"
				" " ANSI_COLOR_BOLD "true" ANSI_COLOR_RESET "\n");
		}
	}

	return OK;
}

static inline
Error _command_describe(FoldFile* file,
	const struct CommandDescribeArgs* args)
{
	bool is_valid = true;
	if (args->inherit) {
		TRY_OR_ELSE(
			fold_file_validate_inherit(file, &is_valid, NULL),
				_command_all_print_error(ERROR_STRING(_result)));
	}

	printf(ANSI_COLOR_BOLD ANSI_COLOR_BLUE "FOLD" ANSI_COLOR_RESET ":"
		" " ANSI_COLOR_BOLD ANSI_COLOR_WHITE "\"%s\"" ANSI_COLOR_RESET "\n",
			(args->input != NULL) ? args->input : "STDIN");

	printf(ANSI_COLOR_BLUE "file_version" ANSI_COLOR_RESET ":"
		" " ANSI_COLOR_BOLD "%g" ANSI_COLOR_RESET "\n",
			file->version);

	if (file->creator.length != 0) {
		printf(ANSI_COLOR_BLUE "file_creator" ANSI_COLOR_RESET ":");
		printf(" " ANSI_COLOR_BOLD);
		fwrite(file->creator.data, 1, file->creator.length, stdout);
		printf(ANSI_COLOR_RESET "\n");
	}

	if (file->author.length != 0) {
		printf(ANSI_COLOR_BLUE "file_author" ANSI_COLOR_RESET ":");
		printf(" " ANSI_COLOR_BOLD);
		fwrite(file->author.data, 1, file->author.length, stdout);
		printf(ANSI_COLOR_RESET "\n");
	}

	if (file->title.length != 0) {
		printf(ANSI_COLOR_BLUE "file_title" ANSI_COLOR_RESET ":");
		printf(" " ANSI_COLOR_BOLD);
		fwrite(file->title.data, 1, file->title.length, stdout);
		printf(ANSI_COLOR_RESET "\n");
	}

	if (file->description.length != 0) {
		printf(ANSI_COLOR_BLUE "file_description" ANSI_COLOR_RESET ":");
		printf(" " ANSI_COLOR_BOLD);
		fwrite(file->description.data, 1, file->description.length, stdout);
		printf(ANSI_COLOR_RESET "\n");
	}

	if (file->classes.size != 0) {
		printf(ANSI_COLOR_BLUE "file_classes" ANSI_COLOR_RESET ": ");
		ARRAY_FOR_EACH(&file->classes, i, char*, class) {
			printf(ANSI_COLOR_BOLD "%s" ANSI_COLOR_RESET, class);
			if (i != (file->classes.size - 1)) printf(", ");
		}
		printf("\n");
	}

	if (file->frames.size > 1) {
		printf(ANSI_COLOR_BLUE "file_frames" ANSI_COLOR_RESET ":"
			" " ANSI_COLOR_BOLD "%zu" ANSI_COLOR_RESET "\n",
				file->frames.size);
	}

	if (args->all) {
		if NOT(args->reverse) {
			FOR_EACH(index, file->frames.size) {
				TRY(_command_describe_frame(file, index,
					args, is_valid));
			}
		} else {
			FOR_EACH_FROM_END(index, file->frames.size) {
				TRY(_command_describe_frame(file, index,
					args, is_valid));
			}
		}
	} else {
		if NOT(args->reverse) {
			ARRAY_FOR_EACH(&args->frames, _, usize*, index) {
				if NOT(*index < file->frames.size) {
					_command_describe_print_frame_range_error(
						*index, file->frames.size);
				} else {
					TRY(_command_describe_frame(file, *index,
						args, is_valid));
				}
			}
		} else {
			ARRAY_FOR_EACH_FROM_END(&args->frames, _, usize*, index) {
				if NOT(*index < file->frames.size) {
					_command_describe_print_frame_range_error(
						*index, file->frames.size);
				} else {
					TRY(_command_describe_frame(file, *index,
						args, is_valid));
				}
			}
		}
	}
	return OK;
}

static inline
Error execute_describe(const struct CommandDescribeArgs* args) {
	FOLD_FILE_CREATE_OR_ELSE(file,
		_command_all_print_error(ERROR_STRING(_result)));

	TRY_OR_ELSE(
		_command_from_json_file(&file, args->input),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_describe(&file, args),
			fold_file_destroy(&file));

	fold_file_destroy(&file);
	return OK;
}

#endif /* COMMANDS_DESCRIBE_H */
