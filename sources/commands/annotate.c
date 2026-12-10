#include "annotate.h"

int command_annotate(int argc, const char* argv[]) {
	struct CommandAnnotateArgs args;
	command_annotate_args_default(&args);
	array_create(&args.frames, sizeof(int));

	array_create_managed(&args.file_classes, sizeof(String),
		(ArrayDestroyFunction)string_destroy,
		(ArrayCopyFunction)string_copy);

	array_create_managed(&args.frame_classes, sizeof(String),
		(ArrayDestroyFunction)string_destroy,
		(ArrayCopyFunction)string_copy);

	array_create_managed(&args.frame_attributes, sizeof(String),
		(ArrayDestroyFunction)string_destroy,
		(ArrayCopyFunction)string_copy);

	const char* usage[] = {
		"\n" INDENT EXECUTABLE
			" annotate [options]",
		NULL,
	};

	int _;
	const char* __;
	struct argparse_option options[] = {
		OPT_GROUP(ANSI_COLOR_BOLD "Options" ANSI_COLOR_RESET ":"),

		OPT_STRING('o', "output", &args.output,
			"path to the FOLD destination",
			NULL, 0, 0),

		OPT_INTEGER('f', "frame", &_,
			"FOLD frames (multiple)",
			_argparse_append_int, ISIZE(&args.frames), 0),

		OPT_GROUP(ANSI_COLOR_BOLD "File Options" ANSI_COLOR_RESET ":"),

		OPT_STRING('V', "file_version", &__,
			"set file version (default: 1.2)",
			_argparse_parse_double, ISIZE(&args.file_version), 0),

		OPT_STRING('C', "file_creator", &args.file_creator,
			"set file creator",
			NULL, 0, 0),

		OPT_STRING('A', "file_author", &args.file_author,
			"set file author",
			NULL, 0, 0),

		OPT_STRING('T', "file_title", &args.file_title,
			"set file title",
			NULL, 0, 0),

		OPT_STRING('D', "file_description", &args.file_description,
			"set file description",
			NULL, 0, 0),

		OPT_STRING(0, "file_class", &__,
			"set file classes (multiple)",
			_argparse_append_string, ISIZE(&args.file_classes), 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Frame Options" ANSI_COLOR_RESET ":"),

		OPT_STRING('a', "frame_author", &args.frame_author,
			"set frames author",
			NULL, 0, 0),

		OPT_STRING('t', "frame_title", &args.frame_title,
			"set frames title",
			NULL, 0, 0),

		OPT_STRING('d', "frame_description", &args.frame_description,
			"set frames description",
			NULL, 0, 0),

		OPT_STRING(0, "frame_class", &__,
			"set frames classes (multiple)",
			_argparse_append_string, ISIZE(&args.frame_classes), 0),

		OPT_STRING(0, "frame_attribute", &__,
			"set frames attributes (multiple)",
			_argparse_append_string, ISIZE(&args.frame_attributes), 0),

		OPT_STRING('u', "frame_unit", &args.frame_unit,
			"set frames unit",
			NULL, 0, 0),

		OPT_GROUP(ANSI_COLOR_BOLD "Help Options" ANSI_COLOR_RESET ":"),
		OPT_HELP(),
		OPT_END()
	};

	struct argparse argparse;
	argparse_init(&argparse, options, usage, 0);

	argparse_describe(&argparse, "\n"
		ANSI_COLOR_BOLD "Description" ANSI_COLOR_RESET ":\n"
			INDENT "...", NULL);

	argc = argparse_parse(&argparse, argc, argv);
	if (argc > 1) {
		fprintf(stderr, TOO_MANY_ARGUMENTS_ERROR);
		argparse_usage(&argparse);

		array_destroy(&args.frames);
		array_destroy(&args.file_classes);
		array_destroy(&args.frame_classes);
		array_destroy(&args.frame_attributes);
		return EXIT_FAILURE;
	}

	args.input = (argc == 1) ? argv[0] : NULL;
	Error result = execute_annotate(&args);

	array_destroy(&args.frames);
	array_destroy(&args.file_classes);
	array_destroy(&args.frame_classes);
	array_destroy(&args.frame_attributes);
	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}