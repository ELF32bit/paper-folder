#include "annotate.h"

int command_annotate(int argc, const char* argv[]) {
	struct CommandAnnotateArgs args;
	command_annotate_args_default(&args);
	array_create(&args.frames, sizeof(usize));

	/* IMPORTANT: must align with FOLD specification */
	array_create(&args.file_classes, SIZEOF(char, 32));
	array_create(&args.frame_classes, SIZEOF(char, 32));
	array_create(&args.frame_attributes, SIZEOF(char, 32));

	struct ArgparseOption options[] = {
		OPTION_GROUP("Options"),

		OPTION_STRING('o', "output", &args.output,
			"path to the FOLD destination"),

		OPTION_ARRAY_USIZE_RANGE('f', "frames", &args.frames,
			"frame range (dash-separated)"),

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

		OPTION_ARRAY_STRINGS('K', "file_classes", &args.file_classes,
			"set file classes (comma-separated)"),

		OPTION_GROUP("Frame Options"),

		OPTION_STRING('a', "frame_author", &args.frame_author,
			"set frames author"),

		OPTION_STRING('t', "frame_title", &args.frame_title,
			"set frames title"),

		OPTION_STRING('d', "frame_description", &args.frame_description,
			"set frames description"),

		OPTION_ARRAY_STRINGS('k', "frame_classes", &args.frame_classes,
			"set frames classes (comma-separated)"),

		OPTION_ARRAY_STRINGS('l', "frame_attributes", &args.frame_attributes,
			"set frames attributes (comma-separated)"),

		OPTION_STRING('u', "frame_unit", &args.frame_unit,
			"set frames unit"),

		OPTION_GROUP("Other Options"),
		OPTION_HELP,
		OPTION_END
	};

	struct Argparse argparse;
	argparse_create(&argparse, options, 0);

	argparse_describe(&argparse,
		EXECUTABLE " annotate <input> [options]",
		"Annotates FOLD file and frame properties.",
		NULL);

	argc = argparse_parse(&argparse, argc, argv);
	if (argc > 1) {
		fprintf(stderr, TOO_MANY_ARGUMENTS_ERROR);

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