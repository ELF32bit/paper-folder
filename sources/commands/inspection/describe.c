#include "describe.h"

int command_describe(int argc, const char* argv[]) {
	struct CommandDescribeArgs args;
	command_describe_args_default(&args);
	array_create(&args.frames, sizeof(usize));

	struct ArgparseOption options[] = {
		OPTION_GROUP("Options"),

		OPTION_ARRAY_USIZE_RANGE('f', "frames", &args.frames,
			"frame range (dash-separated)"),

		OPTION_BOOL('i', "inherit", &args.inherit,
			"inherit frames"),

		OPTION_BOOL('a', "all", &args.all,
			"describe all frames"),

		OPTION_BOOL('r', "reverse", &args.reverse,
			"reverse frames description"),

		OPTION_GROUP("Other Options"),
		OPTION_HELP,
		OPTION_END
	};

	struct Argparse argparse;
	argparse_create(&argparse, options, 0);

	argparse_describe(&argparse,
		EXECUTABLE " describe <input> [options]",
		"Lists FOLD file and frame properties.",
		NULL);

	argc = argparse_parse(&argparse, argc, argv);
	if (argc > 1) {
		fprintf(stderr, TOO_MANY_ARGUMENTS_ERROR);

		array_destroy(&args.frames);
		return EXIT_FAILURE;
	}

	args.input = (argc == 1) ? argv[0] : NULL;
	Error result = execute_describe(&args);

	array_destroy(&args.frames);
	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}