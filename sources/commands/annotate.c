#include "annotate.h"

int command_annotate(int argc, const char* argv[]) {
	struct CommandAnnotateArgs args;
	command_annotate_args_default(&args);
	array_create(&args.frames, sizeof(usize));

	/* must align with FOLD classes/attributes */
	array_create(&args.file_classes, SIZEOF(char, 32));
	array_create(&args.frame_classes, SIZEOF(char, 32));
	array_create(&args.frame_attributes, SIZEOF(char, 32));

	const char* usage[] = {
		USAGE_PREFIX "annotate <input> [options]",
		NULL,
	};

	const char* _argparse_string = NULL;
	struct argparse_option options[] = {
		OPTION_GROUP("Options"),

		OPTION_STRING('o', "output", &args.output,
			"path to the FOLD destination"),

		OPTION_ARRAY_USIZE('f', "frame", &args.frames,
			"FOLD frames (multiple)"),

		OPTION_GROUP("File Options"),

		OPTION_F64('V', "file_version", &args.file_version,
			"set file version (default: 1.2)"),

		OPTION_STRING('C', "file_creator", &args.file_creator,
			"set file creator"),

		OPTION_STRING('A', "file_author", &args.file_author,
			"set file author"),

		OPTION_STRING('T', "file_title", &args.file_title,
			"set file title"),

		OPTION_STRING('D', "file_description", &args.file_description,
			"set file description"),

		OPTION_ARRAY_STRING(0, "file_classes", &args.file_classes,
			"set file classes (comma-separated)"),

		OPTION_GROUP("Frame Options"),

		OPTION_STRING('a', "frame_author", &args.frame_author,
			"set frames author"),

		OPTION_STRING('t', "frame_title", &args.frame_title,
			"set frames title"),

		OPTION_STRING('d', "frame_description", &args.frame_description,
			"set frames description"),

		OPTION_ARRAY_STRING(0, "frame_classes", &args.frame_classes,
			"set frames classes (comma-separated)"),

		OPTION_ARRAY_STRING(0, "frame_attributes", &args.frame_attributes,
			"set frames attributes (comma-separated)"),

		OPTION_STRING('u', "frame_unit", &args.frame_unit,
			"set frames unit"),

		OPTION_GROUP("Help Options"),
		OPTION_HELP(),
		OPTION_END()
	};

	struct argparse argparse;
	argparse_init(&argparse, options, usage, 0);

	argparse_describe(&argparse, DESCRIPTION_PREFIX
		"...", NULL);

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