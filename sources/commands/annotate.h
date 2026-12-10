#ifndef COMMANDS_ANNOTATE_H
#define COMMANDS_ANNOTATE_H

#include "all.h"
#include "from_json.h"

#include <string.h>

struct CommandAnnotateArgs {
	const char* input;

	/* Options */
	const char* output;
	Array frames;

	/* File Options */
	double file_version;
	const char* file_creator;
	const char* file_author;
	const char* file_title;
	const char* file_description;
	Array file_classes;

	/* Frame Options */
	const char* frame_author;
	const char* frame_title;
	const char* frame_description;
	Array frame_classes;
	Array frame_attributes;
	const char* frame_unit;
};

static inline
void command_annotate_args_default(struct CommandAnnotateArgs* args) {
	memset(args, 0, sizeof(*args));
	args->file_version = FOLD_VERSION;
}

static inline
void _command_annotate_print_frame_range_error(usize index, usize size) {
	fprintf(stderr,
		ANSI_COLOR_BOLD ANSI_COLOR_RED "ERROR" ANSI_COLOR_RESET ":"
		" " ANSI_COLOR_RED "frame %zu is not within 0-%zu range"
		ANSI_COLOR_RESET "\n", index, size);
}

static inline
Error _command_annotate_validate_frame_range(
	const FoldFile* file, const Array* frames)
{
	/* TODO */
	return OK;
}

static inline
Error _command_annotate_frame(FoldFrame* frame,
	const struct CommandAnnotateArgs* args)
{
	if (args->frame_author != NULL) {
		TRY_OR_ELSE(
			string_copy_raw(&frame->author, args->frame_author),
				_command_all_print_error(ERROR_STRING(_result)));
	}
	if (args->frame_title != NULL) {
		TRY_OR_ELSE(
			string_copy_raw(&frame->title, args->frame_title),
				_command_all_print_error(ERROR_STRING(_result)));
	}
	if (args->frame_description != NULL) {
		TRY_OR_ELSE(
			string_copy_raw(&frame->description, args->frame_description),
				_command_all_print_error(ERROR_STRING(_result)));
	}
	if (args->frame_classes.size != 0) {
		array_recreate(&frame->classes);

		TRY_OR_ELSE(
			array_resize(&frame->classes, args->frame_classes.size),
				_command_all_print_error(ERROR_STRING(_result)));

		ARRAY_FOR_EACH(&args->frame_classes, index, String*, class) {
			STRING_BUFFER(class, buffer, frame->classes.element_size);
			array_set(&frame->classes, index, &buffer);
		}
	}
	if (args->frame_attributes.size != 0) {
		array_recreate(&frame->attributes);

		TRY_OR_ELSE(
			array_resize(&frame->attributes, args->frame_attributes.size),
				_command_all_print_error(ERROR_STRING(_result)));

		ARRAY_FOR_EACH(&args->frame_attributes, index, String*, class) {
			STRING_BUFFER(class, buffer, frame->attributes.element_size);
			array_set(&frame->attributes, index, &buffer);
		}
	}
	if (args->frame_unit != NULL) {
		TRY_OR_ELSE(
			string_copy_raw(&frame->unit, args->frame_unit),
				_command_all_print_error(ERROR_STRING(_result)));
	}
	return OK;
}

static inline
Error _command_annotate(FoldFile* file,
	const struct CommandAnnotateArgs* args)
{
	file->version = args->file_version;

	if (args->file_creator != NULL) {
		TRY_OR_ELSE(
			string_copy_raw(&file->creator, args->file_creator),
				_command_all_print_error(ERROR_STRING(_result)));
	}
	if (args->file_author != NULL) {
		TRY_OR_ELSE(
			string_copy_raw(&file->author, args->file_author),
				_command_all_print_error(ERROR_STRING(_result)));
	}
	if (args->file_title != NULL) {
		TRY_OR_ELSE(
			string_copy_raw(&file->title, args->file_title),
				_command_all_print_error(ERROR_STRING(_result)));
	}
	if (args->file_description != NULL) {
		TRY_OR_ELSE(
			string_copy_raw(&file->description, args->file_description),
				_command_all_print_error(ERROR_STRING(_result)));
	}
	if (args->file_classes.size != 0) {
		array_recreate(&file->classes);

		TRY_OR_ELSE(
			array_resize(&file->classes, args->file_classes.size),
				_command_all_print_error(ERROR_STRING(_result)));

		ARRAY_FOR_EACH(&args->file_classes, index, String*, class) {
			STRING_BUFFER(class, buffer, file->classes.element_size);
			array_set(&file->classes, index, &buffer);
		}
	}
	/* TODO */
	return OK;
}

static inline
Error execute_annotate(const struct CommandAnnotateArgs* args) {
	FOLD_FILE_CREATE_OR_ELSE(file,
		_command_all_print_error(ERROR_STRING(_result)));

	TRY_OR_ELSE(
		_command_from_json_file(&file, args->input),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_annotate_validate_frame_range(&file, &args->frames),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_annotate(&file, args),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_to_json_file(&file, args->output, false),
			fold_file_destroy(&file));

	fold_file_destroy(&file);
	return OK;
}

#endif /* COMMANDS_ANNOTATE_H */
