#include "describe.h"

int command_describe(int argc, const char* argv[]) {
	struct CommandDescribeArgs args;
	command_describe_args_default(&args);
	array_create(&args.frames, sizeof(usize));

	const char* usage[] = {
		USAGE_PREFIX "describe <input> [options]",
		NULL,
	};

	int _argparse_bool = 0;
	const char* _argparse_string = NULL;
	struct argparse_option options[] = {
		OPTION_GROUP("Options"),

		OPTION_ARRAY_USIZE('f', "frame", &args.frames,
			"FOLD frames (multiple)"),

		OPTION_BOOL('i', "inherit", &args.inherit,
			"inherit frames"),

		OPTION_BOOL('a', "all", &args.all,
			"describe all frames"),

		OPTION_BOOL('r', "reverse", &args.reverse,
			"reverse frames description"),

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
		return EXIT_FAILURE;
	}

	args.input = (argc == 1) ? argv[0] : NULL;
	Error result = execute_describe(&args);

	array_destroy(&args.frames);
	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}