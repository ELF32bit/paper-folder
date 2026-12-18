#ifndef COMMANDS_ANNOTATE_H
#define COMMANDS_ANNOTATE_H

#include "../all.h"
#include "../from/json.h"
#include "../inspection/describe.h"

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
Error _command_annotate_validate_frames_range(const FoldFile* file,
	const Array* frames)
{
	bool is_valid = true;
	ARRAY_FOR_EACH(frames, _, usize*, index) {
		if NOT(*index < file->frames.size) {
			_command_describe_print_frame_range_error(
				*index, file->frames.size);
			is_valid = false;
		}
	}
	return is_valid
		? OK : ERROR;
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

		ARRAY_FOR_EACH(&args->frame_classes, index, char*, class) {
			array_set(&frame->classes, index, class);
		}
	}
	if (args->frame_attributes.size != 0) {
		array_recreate(&frame->attributes);

		TRY_OR_ELSE(
			array_resize(&frame->attributes, args->frame_attributes.size),
				_command_all_print_error(ERROR_STRING(_result)));

		ARRAY_FOR_EACH(&args->frame_attributes, index, char*, attribute) {
			array_set(&frame->attributes, index, attribute);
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
	TRY(_command_annotate_validate_frames_range(file, &args->frames));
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

		ARRAY_FOR_EACH(&args->file_classes, index, char*, class) {
			array_set(&file->classes, index, class);
		}
	}
	ARRAY_FOR_EACH(&args->frames, _, usize*, index) {
		FoldFrame* frame = array_get(&file->frames, *index);
		TRY(_command_annotate_frame(frame, args));
	}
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
		_command_annotate(&file, args),
			fold_file_destroy(&file));

	TRY_OR_ELSE(
		_command_to_json_file(&file, args->output, false),
			fold_file_destroy(&file));

	fold_file_destroy(&file);
	return OK;
}

#endif /* COMMANDS_ANNOTATE_H */
