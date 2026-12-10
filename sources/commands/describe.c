#include "describe.h"

int command_describe(int argc, const char* argv[]) {
	struct CommandDescribeArgs args;
	command_describe_args_default(&args);
	array_create(&args.frames, sizeof(int));

	const char* usage[] = {
		"\n" INDENT EXECUTABLE
			" describe [options]",
		NULL,
	};

	int _;
	struct argparse_option options[] = {
		OPT_GROUP(ANSI_COLOR_BOLD "Options" ANSI_COLOR_RESET ":"),

		OPT_INTEGER('f', "frame", &_,
			"FOLD frames (multiple)",
			_argparse_append_int, ISIZE(&args.frames), 0),

		OPT_BOOLEAN('i', "inherit", &args.inherit,
			"inherit frames",
			NULL, 0, 0),

		OPT_BOOLEAN('a', "all", &args.all,
			"describe all frames",
			NULL, 0, 0),

		OPT_BOOLEAN('r', "reverse", &args.reverse,
			"reverse frames description",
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
		return EXIT_FAILURE;
	}

	args.input = (argc == 1) ? argv[0] : NULL;
	Error result = execute_describe(&args);

	array_destroy(&args.frames);
	return IS_ERROR(result)
		? EXIT_FAILURE : EXIT_SUCCESS;
}